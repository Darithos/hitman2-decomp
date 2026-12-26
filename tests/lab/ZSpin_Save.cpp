// Differential test: ZSpin_Save (0x004AD9F0, __thiscall, one stack argument = the stream, RET 4) against the original code. Direct callees, all __thiscall on the stream with one argument and RET 4,
// random full EAX: 0x0042BE80, 0x0042BE00, 0x0042BD80, 0x0042BDC0 (sites 0x004ADA07, 0x004ADA17, 0x004ADA27, 0x004ADA37, 0x004ADA45, 0x004ADA53, 0x004ADA65, 0x004ADA73, 0x004ADA81, 0x004ADA8F). The logged arguments show the pointers this+off or the zero-extended values; the upper 24 bits of the LAST result reach EAX
// (compared in full); the post-state includes the cleared bit 6 of this+8.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZSpin_Save.cpp"

LAB_TEST(0x004AD9F0, 171, ZSpin_Save) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004AD9F0;
    lab::CallMocks cm;
    cm.mock(0x0042BE80, (void*)&lab::MockU32<0x0042BE80, uint32_t>::fn);
    cm.mock(0x0042BE00, (void*)&lab::MockU32<0x0042BE00, uint32_t>::fn);
    cm.mock(0x0042BD80, (void*)&lab::MockU32<0x0042BD80, uint32_t>::fn);
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.sites({0x004ADA07, 0x004ADA17, 0x004ADA27, 0x004ADA37, 0x004ADA45, 0x004ADA53, 0x004ADA65, 0x004ADA73, 0x004ADA81, 0x004ADA8F});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t stream[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZSpin_Save(self, nullptr, stream); });
    }
}
