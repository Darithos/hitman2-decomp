// Differential test: ZParticleEmitter_Save (0x004B6F50, __thiscall, one stack argument, RET 4) against the original code. Mocks (callmock.h): 0x0042BDC0 (WriteDword, sites 0x004B6F6B / 0x004B6F72 /
// 0x004B6F7D / 0x004B6F8C / 0x004B6FAA) and 0x0042BE00 (WriteByte, site 0x004B6F9C): __thiscall, one argument (RET 4), random full EAX. The second write is chained to the RESULT of the first (its ECX is
// the random value the first mock returned, logged by the mock). EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZParticleEmitter_Save.cpp"

LAB_TEST(0x004B6F50, 102, ZParticleEmitter_Save) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004B6F50;
    lab::CallMocks cm;
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.mock(0x0042BE00, (void*)&lab::MockU32<0x0042BE00, uint32_t>::fn);
    cm.sites({0x004B6F6B, 0x004B6F72, 0x004B6F7D, 0x004B6F8C, 0x004B6F9C, 0x004B6FAA});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x150];
    alignas(16) uint8_t stream[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZParticleEmitter_Save(self, nullptr, stream); });
    }
}
