// Differential test: ZHM2MovementGuideToMatPos_ZHM2MovementGuideToMatPos (0x0052B900, constructor) against the original code. The base constructor 0x00457BA0 (__thiscall, two stack
// arguments, RET 8) is mocked: it logs ECX and both arguments (so a swapped or dropped argument shows) and returns a random EAX (dead in the original). EAX = this is compared in full, and
// the block (a1 field, vtable, the two bytes) after the call.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZHM2MovementGuideToMatPos_ZHM2MovementGuideToMatPos.cpp"

LAB_TEST(0x0052B900, 43, ZHM2MovementGuideToMatPos_ZHM2MovementGuideToMatPos) {
    typedef void*(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0052B900;
    lab::CallMocks cm;
    cm.mock(0x00457BA0, (void*)&lab::MockU32<0x00457BA0, uint32_t, uint32_t>::fn);
    cm.sites({0x0052B90E});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::ZHM2MovementGuideToMatPos_ZHM2MovementGuideToMatPos(self, nullptr, a1, a2); });
    }
}
