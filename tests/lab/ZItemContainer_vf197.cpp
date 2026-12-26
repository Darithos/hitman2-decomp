// Differential test: ZItemContainer_vf197 (0x004799E0) against the original code. Virtual slot 9 and the direct call 0x00479820 are mocked.
// Compares: full EAX (low byte forced to 1, upper 24 bits from the 0x00479820 result), the call log (slot 9 result is passed on to 0x00479820) and the post-state
// (flag bit 6 at +0x08 cleared, nothing else touched).
#include "lab.h"
#include "callmock.h"
#include "../../src/items/ZItemContainer_vf197.cpp"

LAB_TEST(0x004799E0, 31, ZItemContainer_vf197) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004799E0;
    lab::MockVT vt;
    vt.set(9, (void*)&lab::MockU32<9>::fn);                                          // no stack args, full random EAX
    lab::CallMocks cm;
    cm.mock(0x00479820, (void*)&lab::MockU32<0x00479820, uint32_t>::fn);             // __thiscall callee, 1 stack arg
    cm.sites({0x004799F4});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        switch (c.rng.below(5)) {                                                    // the flag word: bit 6 set / clear / all ones / zero / random
            case 0: lab::put32(self, 8, lab::get32(self, 8) | 0x40u); break;
            case 1: lab::put32(self, 8, lab::get32(self, 8) & ~0x40u); break;
            case 2: lab::put32(self, 8, 0xFFFFFFFFu); break;
            case 3: lab::put32(self, 8, 0u); break;
            default: break;
        }
        const uint32_t arg = c.rng.u32();                                            // the (unused) stack argument
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::ZItemContainer_vf197(self, nullptr, arg); });
    }
}
