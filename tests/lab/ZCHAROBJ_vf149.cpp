// Differential test: ZCHAROBJ_vf149 (0x004BB7D0), set the name string. Lab v2 + global fixture (g_pSysInterface 0x006A8C64 is only used as the ECX VALUE of two calls: a plain declared global).
//   Mocked: __cdecl _strcmpi 0x00619070 (0 about a quarter of the time), 0x004141A0 / 0x004140C0 (__thiscall RET 4; the alloc mock returns a scripted pointer into a test buffer, so the
//   byte-copy loop runs on real memory, separate from or overlapping the source from below), string ctor 0x005B2980 (fills the whole 0x80-byte local with scripted bytes, logs only its
//   argument: the local's address is a stack address), string assign 0x005B2B60 (logs this + a hash of the 0x80 bytes of the string it is given), string dtor 0x005B28D0 (logs a hash of
//   the 0x80 bytes; returns a random EAX which is part of the function's EAX on the empty-name path), 0x004BB3E0 (random full EAX = the function's EAX on the main path), and virtual slot 133.
//   Inputs: [this+0x9C] zero / non-zero, name NULL / "" / 1 byte / many bytes (also > 0x7C), the strcmp result; the arena is compared byte for byte (the copy, the zeroing of [this+0x9C]).
//   The string-instruction paths (repne scasb strlen + the byte copy loop) are driven with lengths 1..0x180; EAX is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZCHAROBJ_vf149.cpp"

namespace {
uint8_t* g_dst = nullptr;
uint32_t Hash80(const void* p) {
    uint32_t h = 2166136261u;
    for (int i = 0; i < 0x80; ++i) h = (h ^ static_cast<const uint8_t*>(p)[i]) * 16777619u;
    return h;
}
uint32_t __cdecl StrCmpI(uint32_t a, uint32_t b) {
    lab::rec(0x00619070u, nullptr, a, b);
    const uint32_t r = lab::ret32();
    return (r & 3) == 0 ? 0u : (r | 1u);
}
uint32_t __fastcall Free(void* self, void*, uint32_t p) { lab::rec(0x004141A0u, self, p); return lab::ret32(); }
uint32_t __fastcall Alloc(void* self, void*, uint32_t n) { lab::rec(0x004140C0u, self, n); return (uint32_t)(uintptr_t)g_dst; }
uint32_t __fastcall StrCtor(void* self, void*, const void* lit) {
    lab::rec(0x005B2980u, nullptr, lit);
    for (int i = 0; i < 0x80; i += 4) { const uint32_t v = lab::ret32(); memcpy(static_cast<uint8_t*>(self) + i, &v, 4); }
    return lab::ret32();
}
uint32_t __fastcall StrAssign(void* self, void*, const void* other) {
    lab::rec(0x005B2B60u, self, Hash80(other));
    return lab::ret32();
}
uint32_t __fastcall StrDtor(void* self, void*) {
    lab::rec(0x005B28D0u, nullptr, Hash80(self));
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004BB7D0, 331, ZCHAROBJ_vf149) {
    typedef uint32_t(__thiscall * Fn)(void*, const char*);                             // RET 4
    const Fn original = (Fn)0x004BB7D0;
    lab::CallMocks cm;
    cm.mock(0x00619070, (void*)&StrCmpI);
    cm.mock(0x004141A0, (void*)&Free);
    cm.mock(0x004140C0, (void*)&Alloc);
    cm.mock(0x005B2980, (void*)&StrCtor);
    cm.mock(0x005B2B60, (void*)&StrAssign);
    cm.mock(0x005B28D0, (void*)&StrDtor);
    cm.mock(0x004BB3E0, (void*)&lab::MockU32<0x004BB3E0>::fn);
    cm.sites({0x004BB802, 0x004BB81F, 0x004BB84B, 0x004BB873, 0x004BB88E, 0x004BB8A2, 0x004BB8A9, 0x004BB8C6, 0x004BB8E4, 0x004BB8FB});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(133, (void*)&lab::MockU32<133>::fn);
    alignas(16) static uint8_t self[0x200];
    alignas(16) static uint8_t strs[0x800];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(strs, sizeof strs);
    sc.global(0x006A8C64, 4);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, strs, sizeof strs);
        sc.randomizeGlobals(c.rng);
        lab::putp(self, 0, vt.slot);
        const uint32_t cur = c.rng.below(3) == 0 ? 0u : (c.rng.u32() | 1u);              // [this+0x9C]: no old name / a (never dereferenced) old pointer
        lab::put32(self, 0x9C, cur);
        // the name: NULL, "", short, long
        const char* name;
        uint32_t len;
        switch (c.rng.below(8)) {
            case 0: name = nullptr; len = 0; break;
            case 1: len = 0; name = reinterpret_cast<const char*>(strs + 0x300 + c.rng.below(4)); break;
            case 2: len = 1; name = reinterpret_cast<const char*>(strs + 0x300 + c.rng.below(4)); break;
            case 3: len = 0x7B + c.rng.below(4); name = reinterpret_cast<const char*>(strs + 0x300 + c.rng.below(4)); break;     // around the 0x7C inline limit
            case 4: len = 0x100 + c.rng.below(0x80); name = reinterpret_cast<const char*>(strs + 0x300 + c.rng.below(4)); break;
            default: len = 1 + c.rng.below(60); name = reinterpret_cast<const char*>(strs + 0x300 + c.rng.below(4)); break;
        }
        if (name) {
            uint8_t* w = const_cast<uint8_t*>(reinterpret_cast<const uint8_t*>(name));
            for (uint32_t k = 0; k < len; ++k) if (w[k] == 0) w[k] = 0x41 + (uint8_t)(k % 26);
            w[len] = 0;
        }
        // the allocation: separate from the name, or overlapping it from below (dst < src: the forward copy is well defined)
        uint8_t* dst = strs + 0x20 + c.rng.below(8);
        if (name && c.rng.below(3) == 0) {
            const uint32_t k = 1 + c.rng.below(len < 6 ? 6 : 40);
            dst = const_cast<uint8_t*>(reinterpret_cast<const uint8_t*>(name)) - k;
        }
        g_dst = dst;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, name); }, [&] { return h2::impl::ZCHAROBJ_vf149(self, nullptr, name); });
    }
}
