// Differential test: ZDiscoMove_Init (0x004ADFD0, __thiscall, two stack arguments (unused a1, reader), RET 8; EAX = the pointer into the owner's transform block) against the original code.
// Mocked at their sites (all __thiscall on the reader, no stack arguments): 0x005C1240 x9 (float in ST0), 0x005C1330 (EAX, zero about half of the time) and 0x005C1430. The .rdata float
// constant 0x00640838 is real. [this+0x6E] -> an owner whose +8 points at a block holding the three floats at +0x24. Return value and every block compared; the x87 stack must balance.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZDiscoMove_Init.cpp"

LAB_TEST(0x004ADFD0, 319, ZDiscoMove_Init) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, void*);
    const Fn original = (Fn)0x004ADFD0;
    lab::CallMocks cm;
    cm.mock(0x005C1240, (void*)&lab::MockF32<0x005C1240>::fn);
    cm.mock(0x005C1330, (void*)&lab::MockZ<0x005C1330>::fn);
    cm.mock(0x005C1430, (void*)&lab::MockU32<0x005C1430>::fn);
    cm.sites({0x004ADFDC, 0x004ADFEF, 0x004AE00A, 0x004AE01D, 0x004AE036, 0x004AE049, 0x004AE062, 0x004AE06F, 0x004AE07C, 0x004AE089, 0x004AE092});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t owner[0x10];
    alignas(16) uint8_t xf[0x40];
    alignas(16) uint8_t reader[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(owner, sizeof owner);
    sc.add(xf, sizeof xf);
    sc.add(reader, sizeof reader);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, owner, sizeof owner);
        lab::fill(c.rng, xf, sizeof xf);
        lab::fill(c.rng, reader, sizeof reader);
        lab::putp(self, 0x6E, owner);
        lab::putp(owner, 8, xf);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, reader); }, [&] { return h2::impl::ZDiscoMove_Init(self, nullptr, a1, reader); });
    }
}
