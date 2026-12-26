// Differential test: CGeometryToggle_Load (0x004D4AB0, __thiscall, one stack argument = the stream object, RET 4) against the original code. The three stream calls are mocked (0x0042C010 twice
// and 0x0042BE20: __thiscall, one stack argument, RET 4; the call log records ECX = the stream and the argument this+0x72 / 0x11E / 0x1CC). EAX = (last call's result & 0xFFFFFF00) | 1 is
// compared in full; bit 0x40 of [this+8] must be cleared and the rest of the block unchanged.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/CGeometryToggle_Load.cpp"

LAB_TEST(0x004D4AB0, 63, CGeometryToggle_Load) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004D4AB0;
    lab::CallMocks cm;
    cm.mock(0x0042C010, (void*)&lab::MockU32<0x0042C010, uint32_t>::fn);
    cm.mock(0x0042BE20, (void*)&lab::MockU32<0x0042BE20, uint32_t>::fn);
    cm.sites({0x004D4AC7, 0x004D4AD5, 0x004D4AE3});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x200], stream[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::CGeometryToggle_Load(self, nullptr, stream); });
    }
}
