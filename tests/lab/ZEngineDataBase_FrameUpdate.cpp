// Differential test: ZEngineDataBase_FrameUpdate (0x004240F0) against the original code. The tail jump 0x004240FA -> 0x004251B0 (__thiscall, no args) is mocked: it logs ECX
// (= this->0xC4) and returns a random full EAX. The original is called through lab::EaxThunk with a random entry EAX (entryEax of ours): the null path returns it unchanged.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/ZEngineDataBase_FrameUpdate.cpp"

LAB_TEST(0x004240F0, 16, ZEngineDataBase_FrameUpdate) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x004240F0);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x004251B0, (void*)&lab::MockU32<0x004251B0>::fn);
    cm.sites({0x004240FA});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xD0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (c.rng.below(3) == 0) lab::put32(self, 0xC4, 0);         // sub-object null a third of the time
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZEngineDataBase_FrameUpdate(self, k); });
    }
}
