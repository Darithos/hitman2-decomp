// Differential test: ZViewNotifyCheckBox_Save (0x004B8430) against the original code. The callee 0x0042BDC0 (__thiscall on the stream, one stack argument, RET 4, returns all of EAX) is a
// MockU32; the result is (r & 0xFFFFFF00) | 1 and compared in full. The flag word at this+8 (bit 0x40 cleared) is in the post-state; the value written is this+0x76 (logged by the mock).
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZViewNotifyCheckBox_Save.cpp"

LAB_TEST(0x004B8430, 27, ZViewNotifyCheckBox_Save) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004B8430;
    lab::CallMocks cm;
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.sites({0x004B8441});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        void* stream = (void*)(uintptr_t)c.rng.u32();                    // only passed on (the callee is mocked)
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZViewNotifyCheckBox_Save(self, nullptr, stream); });
    }
}
