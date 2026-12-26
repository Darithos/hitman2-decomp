// Differential test: ZCONTROL_vf191 (0x004BF830) against the original code. Global fixture 0x006A8C64 (g_pSysInterface, sysif.h). The direct call 0x00424310 (GeomPtrToRef, ECX = the
// engine block, 1 argument) is mocked at all four call sites. The selector a2 is driven over the jump-table range 1..4 and its boundaries (0, 5, 0xFFFFFFFF, 0x80000000, random):
// each of the four table targets executes. EAX = the callee's result or a2-1.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/ui/ZCONTROL_vf191.cpp"

LAB_TEST(0x004BF830, 141, ZCONTROL_vf191) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004BF830;
    lab::CallMocks cm;
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.sites({0x004BF855, 0x004BF872, 0x004BF88E, 0x004BF8AE});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    static const uint32_t sels[] = {0, 1, 2, 3, 4, 5, 6, 0xFFFFFFFFu, 0x80000000u, 0x80000001u};
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        const uint32_t a1 = c.rng.u32();
        const uint32_t a2 = (i % 3 == 2) ? c.rng.u32() : sels[c.rng.below(sizeof sels / sizeof sels[0])];
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::ZCONTROL_vf191(self, nullptr, a1, a2); });
    }
}
