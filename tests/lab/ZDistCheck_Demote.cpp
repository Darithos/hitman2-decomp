// Differential test: ZDistCheck_Demote (0x00488250, __thiscall, one stack argument, RET 4) against the original code. One direct callee 0x00488190 (section lookup, __thiscall, RET 4, reads ECX) mocked
// with a naked-free fastcall mock returning a section number 0..7 (the real one returns 0..7 or traps). The boundary table at this+0x604 (8 dwords) holds small values from a pool so that the equality
// tests of the loop hit and miss; the item table at this+4 is random. idx is a small index (b == idx cases) or any slot < 0x180. EAX (= the old boundary) is compared in full, and the whole block.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZDistCheck_Demote.cpp"

namespace {
uint32_t __fastcall zdd_M190(void* self, void*, uint32_t a) {
    lab::rec(0x00488190, self, a);
    return lab::ret32() % 8u;
}
}

LAB_TEST(0x00488250, 107, ZDistCheck_Demote) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00488250;
    lab::CallMocks cm;
    cm.mock(0x00488190, (void*)&zdd_M190);
    cm.sites({0x0048825A});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x800];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t poolN = 1 + c.rng.below(4);
        for (uint32_t k = 0; k < 9; ++k) lab::put32(self, 0x604 + k * 4, c.rng.below(poolN));
        uint32_t idx;
        switch (c.rng.below(3)) {
            case 0: idx = c.rng.below(5); break;                 // equals the boundary value often
            case 1: idx = c.rng.below(0x180); break;
            default: idx = c.rng.below(poolN); break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, idx); }, [&] { return h2::impl::ZDistCheck_Demote(self, nullptr, idx); });
    }
}
