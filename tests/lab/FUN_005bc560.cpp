// Differential test: FUN_005bc560 (0x005BC560, __thiscall, two stack arguments, RET 8). a2 = 3-dword position, a1 = 9-dword matrix block; `repe cmpsd` compares a2 with this+0x24 (3 dwords) and
// a1 with this+0 (6 dwords); when both match the function returns this+0x24 untouched; otherwise it stores a2, sets bit 0x100000 in [this+0x3C], calls 0x005C2080 (ECX = this, EDX = a1, plain RET,
// copies 9 dwords: mocked at 0x005BC5B1 with a mock that logs ECX/EDX and does the copy), sets the bit again and calls slot 0 (one stack argument = this) of the object at
// [[[0x006643D8]]+0x98]+0x5D1B] (0x006643D8 is an .rdata constant holding 0x006A8C64 = &g_pSysInterface). That mock is a naked pass-through (entry EAX = g_pSysInterface's value);
// EAX compared in full. The cases cover: all equal, only a1 differs (each dword), only a2 differs (each of the 6 compared dwords, and the 3 uncompared ones = equal path), both differ.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005bc560.cpp"

namespace {
uint32_t __fastcall sti_c560_M2080(void* self, void* edx) {
    lab::rec(0x005C2080, self, edx);
    std::memcpy(self, edx, 36);
    return lab::ret32();
}
uint32_t sti_c560_res(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __cdecl sti_c560_H0(uint32_t eaxIn, void* ecxIn, uint32_t a) { lab::rec(0, ecxIn, a); return sti_c560_res(eaxIn); }
__declspec(naked) void sti_c560_M0() { __asm { push dword ptr [esp + 4]
                                               push ecx
                                               push eax
                                               call sti_c560_H0
                                               add  esp, 12
                                               ret  4 } }
} // namespace

LAB_TEST(0x005BC560, 121, FUN_005bc560) {
    typedef uint32_t(__thiscall * Fn)(void*, const uint32_t*, const uint32_t*);  // (this, a1 = matrix, a2 = position)
    const Fn original = (Fn)0x005BC560;
    lab::CallMocks cm;
    cm.mock(0x005C2080, (void*)&sti_c560_M2080);
    cm.sites({0x005BC5B1});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x60];
    alignas(16) uint8_t pos[16];
    alignas(16) uint8_t mat[0x30];
    alignas(16) uint8_t sysblk[0x200];
    alignas(16) uint8_t eng[0x5E00];
    alignas(16) uint8_t obj[0x40];
    lab::MockVT vt;
    vt.set(0, (void*)&sti_c560_M0);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(pos, sizeof pos);
    sc.add(mat, sizeof mat);
    sc.add(eng, sizeof eng);
    sc.add(obj, sizeof obj);
    sc.globalPtr(0x006A8C64, sysblk, sizeof sysblk);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, pos, sizeof pos);
        lab::fill(c.rng, mat, sizeof mat);
        lab::fill(c.rng, sysblk, sizeof sysblk);
        lab::fill(c.rng, eng, sizeof eng);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(sysblk, 0x98, eng);
        lab::putp(eng, 0x5D1B, obj);
        lab::putp(obj, 0, vt.slot);
        // start from "all equal", then break one thing
        std::memcpy(pos, self + 0x24, 12);
        std::memcpy(mat, self, 24);
        switch (c.rng.below(5)) {
            case 0: break;                                                       // all equal
            case 1: pos[c.rng.below(12)] ^= (uint8_t)(1u << c.rng.below(8)); break;   // a1 differs
            case 2: mat[c.rng.below(24)] ^= (uint8_t)(1u << c.rng.below(8)); break;   // a2 differs (compared part)
            case 3: mat[24 + c.rng.below(24)] ^= 0x55; break;                         // a2 differs in the uncompared part: still equal
            default: pos[c.rng.below(12)] ^= 1; mat[c.rng.below(24)] ^= 1; break;     // both
        }
        lab::Both(c, sc, c.rng.u32(),
                  [&] { return original(self, reinterpret_cast<const uint32_t*>(mat), reinterpret_cast<const uint32_t*>(pos)); },
                  [&] { return h2::impl::FUN_005bc560(self, nullptr, reinterpret_cast<const uint32_t*>(mat), reinterpret_cast<const uint32_t*>(pos)); });
    }
}
