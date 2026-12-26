// Differential test: ZSpin_Load (0x004ADAA0, __thiscall, one stack argument = the stream, RET 4) against the original code. Direct callees, all __thiscall on the stream with one argument and RET 4,
// random full EAX: 0x0042BEA0, 0x0042BE20, 0x0042BDA0, 0x0042BDE0 (sites 0x004ADAB7, 0x004ADAC5, 0x004ADAD3, 0x004ADAE1, 0x004ADAEC, 0x004ADAF7, 0x004ADB05, 0x004ADB13, 0x004ADB21, 0x004ADB2F). The logged arguments show the pointers this+off or the zero-extended values; the upper 24 bits of the LAST result reach EAX
// (compared in full); the post-state includes the cleared bit 6 of this+8.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZSpin_Load.cpp"

LAB_TEST(0x004ADAA0, 155, ZSpin_Load) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004ADAA0;
    lab::CallMocks cm;
    cm.mock(0x0042BEA0, (void*)&lab::MockU32<0x0042BEA0, uint32_t>::fn);
    cm.mock(0x0042BE20, (void*)&lab::MockU32<0x0042BE20, uint32_t>::fn);
    cm.mock(0x0042BDA0, (void*)&lab::MockU32<0x0042BDA0, uint32_t>::fn);
    cm.mock(0x0042BDE0, (void*)&lab::MockU32<0x0042BDE0, uint32_t>::fn);
    cm.sites({0x004ADAB7, 0x004ADAC5, 0x004ADAD3, 0x004ADAE1, 0x004ADAEC, 0x004ADAF7, 0x004ADB05, 0x004ADB13, 0x004ADB21, 0x004ADB2F});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t stream[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZSpin_Load(self, nullptr, stream); });
    }
}
