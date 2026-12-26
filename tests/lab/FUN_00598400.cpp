// Differential test: FUN_00598400 (0x00598400). __thiscall, one stack argument (the save stream), RET 4. Fourteen direct calls to 0x0042BDC0 (ZSaveGame::operator<<(int): __thiscall, one VALUE
// argument, RET 4) are mocked at their 14 sites (MockU32: logs ECX and the value, returns a scripted EAX); the object dwords this+0 .. this+0x34 are random so a wrong offset or order shows in the
// call log. EAX = (last call result & 0xFFFFFF00) | 1 is compared in full. Run at FNLAB_PC 24 / 53.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00598400.cpp"

LAB_TEST(0x00598400, 168, FUN_00598400) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00598400;
    lab::CallMocks cm;
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.sites({0x0059840D, 0x00598418, 0x00598423, 0x0059842E, 0x00598439, 0x00598444, 0x0059844F, 0x0059845A, 0x00598465, 0x00598470, 0x0059847B, 0x00598486, 0x00598491, 0x0059849C});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t stream[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::FUN_00598400(self, nullptr, stream); });
    }
}
