// Differential test: ZRelayMessage_Save (0x004A1370, RET 4) against the original code. The stream operator<< callees 0x0042BD80 (twice, the value zero-extended from a word) and 0x0042BDC0
// (the dword; __thiscall, RET 4, log ECX = stream and the value) are mocked; the mocks return random full EAX values, so the final EAX = (last result & 0xFFFFFF00) | 1 is compared in full.
// The flag word at +8 is random (bit 0x40 set and clear); the post-state shows the cleared bit and that no field is modified.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZRelayMessage_Save.cpp"

LAB_TEST(0x004A1370, 58, ZRelayMessage_Save) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004A1370;
    lab::CallMocks cm;
    cm.mock(0x0042BD80, (void*)&lab::MockU32<0x0042BD80, uint32_t>::fn);
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.sites({0x004A1385, 0x004A1393, 0x004A139E});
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
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZRelayMessage_Save(self, nullptr, stream); });
    }
}
