// Differential test: FUN_005bcca0 (0x005BCCA0): 0x005C2080(ECX = mat, EDX = this) then vec[0..2] = this[0x24..0x2C]; EAX = vec. The callee (register convention, plain RET, call site 0x005BCCA9) is a
// mock that logs ECX and EDX and fills 36 bytes at [ECX] with scripted bytes (the real one copies [EDX] there). mat and vec are separate blocks, or mat / vec overlap this (the vector is read back
// from this AFTER the callee wrote mat, and each vec dword is written before the next one is read).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005bcca0.cpp"

namespace {
uint32_t __fastcall M5C2080(void* ecxv, void* edxv) {
    lab::rec(0x005C2080, ecxv, edxv);
    for (int k = 0; k < 9; ++k) lab::put32(ecxv, 4 * k, lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005BCCA0, 39, FUN_005bcca0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, void*);
    const Fn original = (Fn)0x005BCCA0;
    lab::CallMocks cm;
    cm.mock(0x005C2080, (void*)&M5C2080);
    cm.sites({0x005BCCA9});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t matb[0x30];
    alignas(16) uint8_t vecb[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(matb, sizeof matb);
    sc.add(vecb, sizeof vecb);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, matb, sizeof matb);
        lab::fill(c.rng, vecb, sizeof vecb);
        uint8_t* mat = matb;
        uint8_t* vec = vecb;
        switch (c.rng.below(6)) {
            case 0: vec = self + 0x24 - 8 + 4 * c.rng.below(5); break;           // the vector overlaps its source
            case 1: mat = self + 0x24 - 32 + 4 * c.rng.below(9); break;          // the matrix write reaches the vector source
            case 2: mat = self + 0x30; break;
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, mat, vec); }, [&] { return h2::impl::FUN_005bcca0(self, nullptr, mat, vec); });
    }
}
