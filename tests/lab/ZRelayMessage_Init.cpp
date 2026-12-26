// Differential test: ZRelayMessage_Init (0x004A1310, RET 8) against the original code. The three reader calls (0x005C1530 twice, 0x005C1430; __thiscall, RET 0, they log ECX = the reader)
// are mocked and return random full-width EAX values, so the word stores (only AX kept: the high half of the mock result must NOT reach the neighbouring fields) and the dword store
// are checked by the post-state; the first stack argument is random and unused. EAX = the third call's result is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZRelayMessage_Init.cpp"

LAB_TEST(0x004A1310, 45, ZRelayMessage_Init) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, void*);
    const Fn original = (Fn)0x004A1310;
    lab::CallMocks cm;
    cm.mock(0x005C1530, (void*)&lab::MockU32<0x005C1530>::fn);
    cm.mock(0x005C1430, (void*)&lab::MockU32<0x005C1430>::fn);
    cm.sites({0x004A131A, 0x004A1325, 0x004A1330});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x90];
    alignas(16) uint8_t reader[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(reader, sizeof reader);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, reader, sizeof reader);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, reader); }, [&] { return h2::impl::ZRelayMessage_Init(self, nullptr, a1, reader); });
    }
}
