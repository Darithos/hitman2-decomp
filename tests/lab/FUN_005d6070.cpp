// Differential test: FUN_005d6070 (0x005D6070, __thiscall, one argument, RET 4) against the original code. The tail-jump target 0x005DCE40 (__thiscall, one stack argument, RET 4, writes all of EAX)
// is mocked at the jmp site (0x005D608B) with a logging mock (ECX = [[this+0xc]+4], argument a1). a1 is null (no store), a block (a store into a1+4), or aliases the very field the function re-reads:
// a1 = this+8 (then a1+4 = this+0xc is overwritten by the store, and the SECOND read of [this+0xc] must see it) or a1+4 = P+4 (a1 = P). The full EAX is compared and every block's post-state.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005d6070.cpp"

LAB_TEST(0x005D6070, 32, FUN_005d6070) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005D6070;
    lab::CallMocks cm;
    cm.mock(0x005DCE40, (void*)&lab::MockU32<0x005DCE40, uint32_t>::fn);
    cm.sites({0x005D608B});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t P[0x20];           // [this+0xc]
    alignas(16) uint8_t Q[0x20];           // what [P+4] points at (the ECX of the target)
    alignas(16) uint8_t other[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(P, sizeof P);
    sc.add(Q, sizeof Q);
    sc.add(other, sizeof other);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, P, sizeof P);
        lab::fill(c.rng, Q, sizeof Q);
        lab::fill(c.rng, other, sizeof other);
        lab::putp(self, 0xC, P);
        lab::putp(P, 4, Q);
        uint32_t a1;
        switch (c.rng.below(6)) {
            case 0: a1 = 0; break;
            case 1: a1 = (uint32_t)(uintptr_t)(self + 8); break;            // a1+4 == this+0xc: the store changes [this+0xc] (the re-read sees `other` or Q's pointer)
            case 2: a1 = (uint32_t)(uintptr_t)P; break;                     // a1+4 == P+4: stores [P+4] onto itself
            case 3: a1 = (uint32_t)(uintptr_t)(P + 0x10); break;
            default: a1 = (uint32_t)(uintptr_t)other; break;
        }
        if (a1 == (uint32_t)(uintptr_t)(self + 8)) lab::putp(P, 4, other);   // so the value stored (= [P+4]) is a usable pointer for the second read
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::FUN_005d6070(self, nullptr, a1); });
    }
}
