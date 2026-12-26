// Differential test: ZEngineDataBase_CheckBaseGeomPtr (0x00422280) against the original code. The tail jump 0x0042228C -> 0x004284C0 (__thiscall, 1 stack arg, RET 4) is mocked: it logs this
// (= this->0x4) and the argument and returns a random full EAX. The original is called through lab::EaxThunk with a random entry EAX (entryEax of ours): the null path returns
// entry & 0xFFFFFF00 (only AL is written), compared in full.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/ZEngineDataBase_CheckBaseGeomPtr.cpp"

LAB_TEST(0x00422280, 17, ZEngineDataBase_CheckBaseGeomPtr) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    lab::EaxThunk th(0x00422280);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x004284C0, (void*)&lab::MockU32<0x004284C0, uint32_t>::fn);
    cm.sites({0x0042228C});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (c.rng.below(3) == 0) lab::put32(self, 0x4, 0);          // sub-object null a third of the time
        void* const geom = (void*)(uintptr_t)c.rng.u32();
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, geom); }, [&] { return h2::impl::ZEngineDataBase_CheckBaseGeomPtr(self, k, geom); });
    }
}
