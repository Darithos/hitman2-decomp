// Differential test: ZGEOM_vf019 (0x0043BEA0, RET 4): this.vf18(); if (!src->0x10) return 0; this.vf17(); [this->0x10 + 0xC] = [src->0x10 + 0xC]; v = that dword again;
// if (v != 0 && v is outside the heap range described by e = [[[0x006A8C64]+0x98]+0x1C47] (UNALIGNED dword; header word at e-8 masked with 0x1FFFFFFF)) [0x006A8C58]->vf45(v);
// then this.vf57(src) (vtable +0xE4, EAX = the vtable pointer at the call) and this.vf1(src) (vtable +0x04, EAX = the vf57 result) whose result is returned.
//   * pointer globals 0x006A8C64 (lab::SysIf) and 0x006A8C58 (a mock object with a vtable; slot 45 = +0xB4) are declared; the heap block e points into has its header word at e-8;
//   * v is driven across the boundaries of the range: v < e, v == e, v == e+size-1, v == e+size (outside: `cmp eax,edx; jc` not taken), v > e+size, e == 0, a header with the top three bits
//     set (the 0x1FFFFFFF mask), and v == 0 (nothing happens);
//   * slots 57 and 1 of this are NAKED pass-throughs (__thiscall, RET 4) that log ECX and the argument and return their ENTRY EAX unchanged half of the time (otherwise a random value, or the
//     entry EAX with its low byte cleared), so the two-step EAX chain (vtable pointer -> vf57 result -> vf1 result) of the original must be reproduced exactly: the full EAX is compared;
//   * the src data block may be missing (early exit, EAX = 0).
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/ZGEOM_vf019.cpp"

namespace {
uint32_t __cdecl H57(void* self, uint32_t eaxIn, uint32_t a1) {
    lab::rec(57u, self, a1);
    const uint32_t r = lab::ret32();
    switch (r & 3u) {
    case 0: return eaxIn;
    case 1: return eaxIn & 0xFFFFFF00u;
    default: return lab::ret32();
    }
}
__declspec(naked) void Mock57() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H57
        add  esp, 12
        ret  4
    }
}
uint32_t __cdecl H1(void* self, uint32_t eaxIn, uint32_t a1) {
    lab::rec(1u, self, a1);
    const uint32_t r = lab::ret32();
    switch (r & 3u) {
    case 0: return eaxIn;
    case 1: return eaxIn & 0xFFFFFF00u;
    default: return lab::ret32();
    }
}
__declspec(naked) void Mock1() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H1
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x0043BEA0, 129, ZGEOM_vf019) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0043BEA0;
    lab::MockVT vtA, vtB, vt58;
    for (lab::MockVT* v : {&vtA, &vtB}) {
        v->set(18, (void*)&lab::MockU32<18>::fn);
        v->set(17, (void*)&lab::MockU32<17>::fn);
        v->set(57, (void*)&Mock57);
        v->set(1, (void*)&Mock1);
    }
    vt58.set(45, (void*)&lab::MockU32<45, uint32_t>::fn);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t blkS[0x20];
    alignas(16) uint8_t src[0x40];
    alignas(16) uint8_t blkO[0x20];
    alignas(16) uint8_t g58[0x40];
    alignas(16) uint8_t hp[0x100];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(blkS, sizeof blkS);
    sc.add(src, sizeof src);
    sc.add(blkO, sizeof blkO);
    sc.add(hp, sizeof hp);
    sys.declare(sc);
    sc.globalPtr(0x006A8C58, g58, sizeof g58);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, blkS, sizeof blkS);
        lab::fill(c.rng, src, sizeof src);
        lab::fill(c.rng, blkO, sizeof blkO);
        lab::fill(c.rng, g58, sizeof g58);
        lab::fill(c.rng, hp, sizeof hp);
        sys.fill(c.rng);
        lab::putp(g58, 0, vt58.slot);
        lab::putp(self, 0, (i & 1) ? vtA.slot : vtB.slot);
        lab::putp(self, 0x10, blkS);
        lab::putp(src, 0x10, c.rng.below(8) == 0 ? nullptr : (void*)blkO);
        // heap description: e points 16 bytes into hp, the header word sits at e-8 = hp+8
        const uint32_t e = (uint32_t)(uintptr_t)(hp + 16);
        const uint32_t size = 4u + c.rng.below(0x40);
        uint32_t hdr = size;
        if (c.rng.below(3) == 0) hdr |= 0xE0000000u;                                    // the 0x1FFFFFFF mask must drop these bits
        lab::put32(hp, 8, hdr);
        uint32_t eng, v;
        switch (c.rng.below(10)) {
        case 0: eng = e; v = e - 1; break;
        case 1: eng = e; v = e; break;
        case 2: eng = e; v = e + size - 1; break;
        case 3: eng = e; v = e + size; break;
        case 4: eng = e; v = e + size + 1; break;
        case 5: eng = e; v = 0; break;
        case 6: eng = 0; v = c.rng.u32() | 1u; break;
        case 7: eng = 0xFFFF0000u; v = 0xFFFE0000u + c.rng.below(0x10000); break;     // v < e
        case 8: eng = e; v = e + c.rng.below(0x80); break;
        default: eng = e; v = c.rng.u32() | 1u; break;
        }
        lab::put32(sys.engine, 0x1C47, eng);
        lab::put32(blkO, 0xC, v);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, src); }, [&] { return h2::impl::ZGEOM_vf019(self, nullptr, src); });
    }
}
