// Differential test: FUN_00447b00 (0x00447B00) against the original code: `if (this) return 0x00447660(this) else 0` (__thiscall, no stack argument). The constructor is mocked at its call
// site 0x00447B2A (thiscall mock: logs ECX, returns a random full EAX); this == null is driven too (the original never dereferences it: no call, EAX = 0). The original's MSVC exception frame
// (fs:[0]) is not compared. EAX is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00447b00.cpp"

LAB_TEST(0x00447B00, 62, FUN_00447b00) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00447B00;
    lab::CallMocks cm;
    cm.mock(0x00447660, (void*)&lab::MockU32<0x00447660>::fn);
    cm.sites({0x00447B2A});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t blk[2][0x20];
    lab::Scene sc;
    sc.add(blk[0], sizeof blk[0]);
    sc.add(blk[1], sizeof blk[1]);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, blk[0], sizeof blk[0]);
        lab::fill(c.rng, blk[1], sizeof blk[1]);
        void* const self = (c.rng.below(4) == 0) ? nullptr : (void*)blk[c.rng.u32() & 1];
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00447b00(self, nullptr); });
    }
}
