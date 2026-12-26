// Differential test: ZBulletMarks_CreateBulletMark (0x0044D5C0) against the original code. The table entry [this + 0x8D8 + index*4] is zero about a third of the time (EAX = 0, no call) and
// otherwise a random value that is only passed on. The only call, 0x0044C260 (__thiscall in effect: ECX = this is handed on, RET 0x10, four stack arguments), is mocked (the log records ECX and
// the four arguments: (a1, entry, a3, 0)); its full EAX result is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/weapons/ZBulletMarks_CreateBulletMark.cpp"

LAB_TEST(0x0044D5C0, 36, ZBulletMarks_CreateBulletMark) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x0044D5C0;
    lab::CallMocks cm;
    cm.mock(0x0044C260, (void*)&lab::MockU32<0x0044C260, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x0044D5DC});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x1000];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t idx = c.rng.below(64);
        if (c.rng.below(3) == 0) lab::put32(self, 0x8D8 + 4 * idx, 0u);
        const uint32_t a1 = c.rng.u32();
        const uint32_t a3 = lab::specialF32(c.rng);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, idx, a3); }, [&] { return h2::impl::ZBulletMarks_CreateBulletMark(self, nullptr, a1, idx, a3); });
    }
}
