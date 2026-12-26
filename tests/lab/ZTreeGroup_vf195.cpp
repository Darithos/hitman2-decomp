// Differential test: ZTreeGroup_vf195 (0x00456510) against the original code. The stream (vtable slot 7 = write(ptr, n)), the five child objects (vtable slot 4) and the direct callees
// 0x005C8D80 / 0x005C9000 / 0x005C9150 / 0x004029D0 are mocked.
//  * the original keeps its working data (obj2, vec3, zero blocks, an in/out size slot) in its own frame, so no stack address is logged: the stream write mock logs n and a hash of
//    min(n,16) bytes behind the pointer (the real content: random vec3 written by the 0x005C9150 mock, the zero blocks, the size slot, the buffer);
//  * the child's slot-4 mock is a NAKED function that, like real callees can, sometimes returns the EAX it was called with (the vtable pointer), sometimes only replaces AL, sometimes a
//    full value (an arena pointer), and sometimes leaves the size slot unwritten: the result EDI is logged by 0x005C8D80 and 0x004029D0, so the thunk that preloads EAX is verified;
//  * the stream write mock randomly re-points the slot dwords (this+0x5D..) between two child objects (never to null): the original re-reads the slot after the first write, so the
//    second child object (0x005C9150 receives it as `this`, [obj+0x10] is read from it) must be the re-read one;
//  * 0x005C8D80 writes seven dwords of obj2 (room check), 0x005C9150 writes the whole 12-byte vector; the return value (the running offset) uses random 32-bit sizes (wrap-around).
// The MSVC 6 exception frame of the original (fs:[0]) is not reproduced.
#include <windows.h>
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZTreeGroup_vf195.cpp"

namespace {
alignas(16) uint8_t g_self[0x100], g_objA[0x40], g_objB[0x40], g_stream[0x20], g_arena[0x40];
alignas(256) lab::MockVT g_cvt;       // child vtable: 256-aligned so that (vtable & ~0xFF) | b stays inside the table
lab::MockVT g_svt;
inline uint32_t U(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }

uint32_t Hash(const void* p, uint32_t n) {
    if (n == 0) return 0x12345678u;
    if (n > 16) n = 16;
    if (IsBadReadPtr(p, n)) return 0xBADBADu;
    uint32_t h = 2166136261u;
    for (uint32_t i = 0; i < n; ++i) h = (h ^ static_cast<const uint8_t*>(p)[i]) * 16777619u;
    return h;
}
uint32_t __fastcall S7(void* self, void*, uint32_t ptr, uint32_t n) {
    lab::rec(7, self, n, Hash((const void*)(uintptr_t)ptr, n));
    const uint32_t r = lab::ret32();
    if ((r & 3) == 0) {                                                        // re-point a non-null slot at the other child
        const uint32_t j = (r >> 2) % 5;
        if (lab::get32(g_self, 0x5D + 4 * j) != 0) lab::putp(g_self, 0x5D + 4 * j, ((r >> 8) & 1) ? (void*)g_objA : (void*)g_objB);
    }
    return lab::ret32();
}
uint32_t __cdecl H4(void* obj, uint32_t eaxIn, uint32_t* out) {
    lab::rec(0x481C90, obj, *out);
    const uint32_t r = lab::ret32();
    switch (r & 3) {
    case 0: *out = lab::ret32(); return U(g_arena);                           // data in the arena, random size
    case 1: return eaxIn;                                                      // writes nothing at all
    case 2: *out = lab::ret32() & 0x1F; return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);   // only AL
    default: *out = 0; return lab::ret32();                                    // a full random value, zero size
    }
}
__declspec(naked) void M481C90() {          // __thiscall, one stack arg (RET 4); entry EAX = the vtable pointer
    __asm {
        mov  edx, [esp + 4]
        push edx
        push eax
        push ecx
        call H4
        add  esp, 12
        ret  4
    }
}
uint32_t __fastcall M5C8D80(void* self, void*, uint32_t arg) {
    lab::rec(0x005C8D80, nullptr, arg, lab::get32(self, 0));
    for (uint32_t i = 4; i < 0x20; i += 4) lab::put32(self, i, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M5C9000(void* self, void*, uint32_t cb) {
    lab::rec(0x005C9000, nullptr, cb, lab::get32(self, 0), lab::get32(self, 0x14));
    return lab::ret32();
}
uint32_t __fastcall M5C9150(void* self, void*, uint32_t out) {
    lab::rec(0x005C9150, self);
    for (uint32_t i = 0; i < 12; i += 4) lab::put32((void*)(uintptr_t)out, i, lab::ret32());
    return lab::ret32();
}
uint32_t __cdecl M4029D0(uint32_t p) {
    lab::rec(0x004029D0, nullptr, p);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00456510, 388, ZTreeGroup_vf195) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t);
    const Fn original = (Fn)0x00456510;
    lab::CallMocks cm;
    cm.mock(0x005C8D80, (void*)&M5C8D80);
    cm.mock(0x005C9000, (void*)&M5C9000);
    cm.mock(0x005C9150, (void*)&M5C9150);
    cm.mock(0x004029D0, (void*)&M4029D0);
    cm.sites({0x0045656F, 0x0045657D, 0x004565A2, 0x00456605});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    g_cvt.set(4, (void*)&M481C90);
    g_svt.set(7, (void*)&S7);
    lab::Scene sc;
    sc.add(g_self, sizeof g_self);
    sc.add(g_objA, sizeof g_objA);
    sc.add(g_objB, sizeof g_objB);
    sc.add(g_stream, sizeof g_stream);
    sc.add(g_arena, sizeof g_arena);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, g_self, sizeof g_self);
        lab::fill(c.rng, g_objA, sizeof g_objA);
        lab::fill(c.rng, g_objB, sizeof g_objB);
        lab::fill(c.rng, g_stream, sizeof g_stream);
        lab::fill(c.rng, g_arena, sizeof g_arena);
        lab::putp(g_objA, 0, g_cvt.slot);
        lab::putp(g_objB, 0, g_cvt.slot);
        lab::putp(g_stream, 0, g_svt.slot);
        const uint32_t mode = c.rng.u32() % 4;                                    // 0: all null, 1: all set, else random per slot
        for (uint32_t j = 0; j < 5; ++j) {
            const uint32_t k = c.rng.u32() % 3;
            const bool set = mode == 1 || (mode >= 2 && k != 0);
            lab::putp(g_self, 0x5D + 4 * j, set ? ((c.rng.u32() & 1) ? (void*)g_objA : (void*)g_objB) : nullptr);
        }
        const uint32_t off = (c.rng.u32() & 7) == 0 ? 0u : c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(g_self, g_stream, off); }, [&] { return h2::impl::ZTreeGroup_vf195(g_self, nullptr, g_stream, off); });
    }
}
