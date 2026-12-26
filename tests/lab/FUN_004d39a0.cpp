// Differential test: FUN_004d39a0 (0x004D39A0, __thiscall, one stack argument = the stream object, RET 4) against the original code. Both stream calls are mocked (0x0042BF00 and 0x0042BD80:
// __thiscall, one stack argument, RET 4; the call log records ECX = the stream and the argument). EAX = (second call's result & 0xFFFFFF00) | 1 is compared in full; bit 0x40 of [this+8]
// must be cleared and the rest of the block unchanged.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004d39a0.cpp"

LAB_TEST(0x004D39A0, 49, FUN_004d39a0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004D39A0;
    lab::CallMocks cm;
    cm.mock(0x0042BF00, (void*)&lab::MockU32<0x0042BF00, uint32_t>::fn);
    cm.mock(0x0042BD80, (void*)&lab::MockU32<0x0042BD80, uint32_t>::fn);
    cm.sites({0x004D39B7, 0x004D39C5});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100], stream[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::FUN_004d39a0(self, nullptr, stream); });
    }
}
