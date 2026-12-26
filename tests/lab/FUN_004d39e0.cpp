// Differential test: FUN_004d39e0 (0x004D39E0, __thiscall, one stack argument = the stream object, RET 4) against the original code. Both stream calls are mocked (0x0042BFA0 and 0x0042BDA0:
// __thiscall, one stack argument, RET 4; the call log records ECX = the stream and the argument, here this+0x72 and this+0x76). EAX = (second call's result & 0xFFFFFF00) | 1 is compared in
// full; bit 0x40 of [this+8] must be cleared and the rest of the block unchanged.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004d39e0.cpp"

LAB_TEST(0x004D39E0, 46, FUN_004d39e0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004D39E0;
    lab::CallMocks cm;
    cm.mock(0x0042BFA0, (void*)&lab::MockU32<0x0042BFA0, uint32_t>::fn);
    cm.mock(0x0042BDA0, (void*)&lab::MockU32<0x0042BDA0, uint32_t>::fn);
    cm.sites({0x004D39F7, 0x004D3A02});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100], stream[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::FUN_004d39e0(self, nullptr, stream); });
    }
}
