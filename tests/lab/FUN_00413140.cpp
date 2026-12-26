// Differential test: FUN_00413140 (0x00413140) against the original (__thiscall, RET 8): a1 == 1 -> return 0x00413110(this, a2) (mocked at its call site 0x0041314C: thiscall,
// one argument, logs ECX and the argument, writes all of EAX), otherwise EAX is the CALLER's EAX (lab::EaxThunk K = `entryEax`).
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_00413140.cpp"

LAB_TEST(0x00413140, 20, FUN_00413140) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    lab::EaxThunk th(0x00413140);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x00413110, (void*)&lab::MockU32<0x00413110, uint32_t>::fn);
    cm.sites({0x0041314C});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = (c.rng.below(3) == 0) ? c.rng.u32() : (c.rng.coin() ? 1u : c.rng.below(3));
        const uint32_t a2 = c.rng.u32();
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::FUN_00413140(self, k, a1, a2); });
    }
}
