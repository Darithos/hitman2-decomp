// Differential test: ZLNKWHANDS_ctor (0x00480460) against the original code. Lab v2 + global fixture g_pSysInterface (0x006A8C64) with the engine object at sys+0x98.
// All callees are mocked: base ctor 0x0046F6F0 (3 args), 0x0046F990 (1 arg), 0x0047FF60 (2 args, twice), the string lookup 0x004206E0 (4 args, 8 times, result stored as a WORD).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZLNKWHANDS_ctor.cpp"

LAB_TEST(0x00480460, 615, ZLNKWHANDS_ctor) {
    typedef void*(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x00480460;
    lab::CallMocks cm;
    cm.mock(0x0046F6F0, (void*)&lab::MockU32<0x0046F6F0, uint32_t, uint32_t, uint32_t>::fn);
    cm.mock(0x0046F990, (void*)&lab::MockU32<0x0046F990, void*>::fn);
    cm.mock(0x0047FF60, (void*)&lab::MockU32<0x0047FF60, uint32_t, void*>::fn);
    cm.mock(0x004206E0, (void*)&lab::MockU32<0x004206E0, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x0048048F, 0x004804A1, 0x004804AF, 0x004804BD, 0x00480590, 0x004805B8, 0x004805E0, 0x00480607, 0x0048062F, 0x00480657, 0x0048067E, 0x004806A6});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x460];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); }, [&] { return h2::impl::ZLNKWHANDS_ctor(self, nullptr, a1, a2, a3); });
    }
}
