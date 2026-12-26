// Differential test: ConstrainedParticleSystem_ctor_004DFEE0 (0x004DFEE0) against the original code. The only call (0x004E3D40, thiscall, no stack args) is mocked: it logs ECX.
// The object block is filled with random bytes, so every byte the constructor does NOT write must survive and every byte it writes (including the odd-offset dwords/bytes) is compared.
// The MSVC 6 exception frame of the original (fs:[0]) is not reproduced.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ConstrainedParticleSystem_ctor_004DFEE0.cpp"

LAB_TEST(0x004DFEE0, 131, ConstrainedParticleSystem_ctor_004DFEE0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x004DFEE0;
    lab::CallMocks cm;
    cm.mock(0x004E3D40, (void*)&lab::MockU32<0x004E3D40>::fn);
    cm.sites({0x004DFF4A});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    alignas(16) uint8_t obj[2][0x80];                       // object is 0x65 bytes; the tail and a second object are guards (EAX must follow ECX)
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        void* const self = obj[c.rng.u32() & 1];
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); }, [&] { return h2::impl::ConstrainedParticleSystem_ctor_004DFEE0(self, nullptr, a1, a2, a3); });
    }
}
