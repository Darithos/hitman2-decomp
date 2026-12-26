// Differential test: FUN_005d62e0 (0x005D62E0, __thiscall, one argument, RET 4) against the original code. The allocator 0x005C9380 (RET 4, reads no ECX) is mocked with a __fastcall mock that logs
// ECX (the original passes `mov ecx,esi`) and its argument and returns a random full EAX. a1 is driven through 0, 1, small, 0xFFFFFFFE (the largest value that still allocates), 0xFFFFFFFF (the
// early exit that never writes EAX) and random. The original is entered with a chosen EAX (lab::EaxThunk); the same value is passed as `entryEax`; the full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005d62e0.cpp"

LAB_TEST(0x005D62E0, 57, FUN_005d62e0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x005D62E0);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x005C9380, (void*)&lab::MockU32<0x005C9380, uint32_t>::fn);
    cm.sites({0x005D6305});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        uint32_t a1;
        switch (c.rng.below(8)) {
            case 0: a1 = 0; break;
            case 1: a1 = 1; break;
            case 2: a1 = 0xFFFFFFFFu; break;
            case 3: a1 = 0xFFFFFFFEu; break;
            case 4: a1 = c.rng.u32() & 0xFF; break;
            default: a1 = c.rng.u32(); break;
        }
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::FUN_005d62e0(self, k, a1); });
    }
}
