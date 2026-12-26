// Differential test: FUN_00594100 (0x00594100, thiscall, RET 8): 0x005C2080 is called with ECX = dst36 (first argument) and EDX = this+0xC (true register convention, no stack argument, plain
// RET); then dst12 (second argument) receives the dwords [this], [this+4], [this+8] and EAX = dst12. The callee mock is a __fastcall(ecx, edx) function that logs BOTH registers and writes
// scripted bytes into the 36-byte destination (so a wrong destination pointer shows up in the post-state), as the real `rep movsd` of 9 dwords would. Cases: separate blocks; dst12 overlapping
// this (the loads and stores interleave in the original: [this+4] is read after [dst12] was written, ...); dst36 overlapping this+0xC..; EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00594100.cpp"

namespace {
uint32_t __fastcall M5C2080(void* dst, void* src) {
    lab::rec(0x005C2080, dst, (uint32_t)(uintptr_t)src);
    for (int i = 0; i < 9; ++i) lab::put32(dst, 4 * i, lab::ret32());
    return lab::ret32();                                         // the real callee leaves EAX alone; the value is dead for the caller
}
} // namespace

LAB_TEST(0x00594100, 39, FUN_00594100) {
    typedef void*(__thiscall * Fn)(void*, void*, void*);
    const Fn original = (Fn)0x00594100;
    lab::CallMocks cm;
    cm.mock(0x005C2080, (void*)&M5C2080);
    cm.sites({0x0059410A});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t d36[0x40];
    alignas(16) uint8_t d12[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(d36, sizeof d36);
    sc.add(d12, sizeof d12);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, d36, sizeof d36);
        lab::fill(c.rng, d12, sizeof d12);
        void* a36 = d36;
        void* a12 = d12;
        switch (i % 6) {
            case 1: a12 = self + 4; break;                           // dst12 overlaps this: [this+4] is written before [this+4]/[this+8] are read
            case 2: a12 = self; break;                               // dst12 == this
            case 3: a36 = self; break;                               // dst36 overlaps this+0xC.. (the mock writes 36 bytes at this)
            case 4: a36 = self + 0x10; a12 = self + 0x30; break;
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a36, a12); }, [&] { return h2::impl::FUN_00594100(self, nullptr, a36, a12); });
    }
}
