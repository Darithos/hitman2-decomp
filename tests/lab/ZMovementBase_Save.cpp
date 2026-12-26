// Differential test: ZMovementBase_Save (0x00458140, __thiscall, one argument, RET 4) against the original code. 0x0042BDC0 (operator<<(stream, int): __thiscall on the STREAM,
// one stack argument, RET 4, writes all of EAX) is mocked; the call log shows ECX (= the stream argument) and the value read from this+0xC. EAX = (result & 0xFFFFFF00) | 1 is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZMovementBase_Save.cpp"

LAB_TEST(0x00458140, 18, ZMovementBase_Save) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00458140;
    lab::CallMocks cm;
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.sites({0x00458148});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20], stream[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZMovementBase_Save(self, nullptr, stream); });
    }
}
