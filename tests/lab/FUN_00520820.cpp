// Differential test: FUN_00520820 (0x00520820) against the original code. The pending byte at +0x11EF is zero on about half of the cases (return with EAX = entry EAX & 0xFFFFFF00, so the original
// is entered through lab::EaxThunk with a random K that is also passed as `entryEax`). Otherwise the byte is cleared and 0x00520870 (`mov eax,[ecx+0x11F0] ... ret`, writes all of EAX) is
// tail-called: mocked at the jmp site 0x00520831 (logs ECX, returns a scripted full EAX).
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_00520820.cpp"

LAB_TEST(0x00520820, 23, FUN_00520820) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x00520820);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x00520870, (void*)&lab::MockU32<0x00520870>::fn);
    cm.sites({0x00520831});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x1300];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (c.rng.below(2) == 0) self[0x11EF] = 0;
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00520820(self, k); });
    }
}
