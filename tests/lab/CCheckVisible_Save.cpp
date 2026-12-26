// Differential test: CCheckVisible_Save (0x0048DDD0). __thiscall, one stack argument (the stream), RET 4. Two virtual calls on the stream (slot 4, 2 stack args) and two direct calls to 0x0042BDC0
// (__thiscall, 1 stack arg) are mocked; EAX = (last call result & 0xFFFFFF00) | 1 is compared in full. The object is 0x15900 bytes (fields up to +0x15846).
#include "lab.h"
#include "callmock.h"
#include "../../src/game/CCheckVisible_Save.cpp"

LAB_TEST(0x0048DDD0, 87, CCheckVisible_Save) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0048DDD0;
    lab::CallMocks cm;
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.sites({0x0048DE0D, 0x0048DE1B});
    if (!cm.ok()) c.fail("call mock setup failed");
    static uint8_t self[0x15900];
    alignas(16) uint8_t stream[0x40];
    lab::MockVT vt;
    vt.set(4, (void*)&lab::MockU32<4, uint32_t, uint32_t>::fn);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::putp(stream, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::CCheckVisible_Save(self, nullptr, stream); });
    }
}
