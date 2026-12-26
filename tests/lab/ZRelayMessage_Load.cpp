// Differential test: ZRelayMessage_Load (0x004A13B0, RET 4) against the original code. The stream operator>> callees 0x0042BDA0 (twice) and 0x0042BDE0 (__thiscall, RET 4, log ECX = stream and the
// destination pointer) are mocked; the mocks return random full EAX values, so the final EAX = (last result & 0xFFFFFF00) | 1 is compared in full. The flag word at +8 is random (bit 0x40 set and clear).
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZRelayMessage_Load.cpp"

LAB_TEST(0x004A13B0, 57, ZRelayMessage_Load) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004A13B0;
    lab::CallMocks cm;
    cm.mock(0x0042BDA0, (void*)&lab::MockU32<0x0042BDA0, uint32_t>::fn);
    cm.mock(0x0042BDE0, (void*)&lab::MockU32<0x0042BDE0, uint32_t>::fn);
    cm.sites({0x004A13C7, 0x004A13D2, 0x004A13DD});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x90];
    alignas(16) uint8_t stream[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        if (i % 3 == 0) lab::put32(self, 8, lab::get32(self, 8) | 0x40u);
        if (i % 3 == 1) lab::put32(self, 8, lab::get32(self, 8) & ~0x40u);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZRelayMessage_Load(self, nullptr, stream); });
    }
}
