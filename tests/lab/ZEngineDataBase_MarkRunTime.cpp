// Differential test: ZEngineDataBase_MarkRunTime (0x0041FCE0) against the original code. The tail jump 0x0041FCF8 -> 0x00427EF0 (__thiscall, no args; the real callee overwrites EAX
// early) is mocked: it logs ECX (= this->0x4) and returns a random full EAX. The original is called through lab::EaxThunk with a random entry EAX (entryEax of ours): the early-return
// paths return (entry & 0xFFFFFF00) | al, compared in full.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/ZEngineDataBase_MarkRunTime.cpp"

LAB_TEST(0x0041FCE0, 30, ZEngineDataBase_MarkRunTime) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x0041FCE0);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x00427EF0, (void*)&lab::MockU32<0x00427EF0>::fn);
    cm.sites({0x0041FCF8});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xC00];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        switch (c.rng.below(3)) {                                  // flag byte: 0 half of the time, else a random non-zero value
            case 0: self[0xBAC] = 0; break;
            case 1: self[0xBAC] = (uint8_t)(c.rng.u32() | 1); break;
            default: self[0xBAC] = 0; break;
        }
        if (c.rng.below(4) == 0) lab::put32(self, 0x4, 0);          // sub-object null a quarter of the time
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZEngineDataBase_MarkRunTime(self, k); });
    }
}
