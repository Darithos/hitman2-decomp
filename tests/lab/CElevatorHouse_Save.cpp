// Differential test: CElevatorHouse_Save (0x004D2870) against the original code. __thiscall, one stack argument (the stream), RET 4.
// Direct callees (all __thiscall on the stream, one argument, RET 4, read from their asm): 0x0042BDC0, 0x0042BD80, 0x0042BE00 (values), 0x0042BE80, 0x0042BFF0 (pointers into this).
// The mocks log ECX and the argument and return a scripted full EAX; the full EAX of the function ((last result & ~0xFF) | 1) and the flag write at this+8 are compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/CElevatorHouse_Save.cpp"

LAB_TEST(0x004D2870, 366, CElevatorHouse_Save) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004D2870;
    lab::CallMocks cm;
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.mock(0x0042BD80, (void*)&lab::MockU32<0x0042BD80, uint32_t>::fn);
    cm.mock(0x0042BE00, (void*)&lab::MockU32<0x0042BE00, uint32_t>::fn);
    cm.mock(0x0042BE80, (void*)&lab::MockU32<0x0042BE80, uint32_t>::fn);
    cm.mock(0x0042BFF0, (void*)&lab::MockU32<0x0042BFF0, uint32_t>::fn);
    cm.sites({0x004D2887, 0x004D2892, 0x004D28A3, 0x004D28B4, 0x004D28C2, 0x004D28D0, 0x004D28DE, 0x004D28EC, 0x004D28FD, 0x004D290E, 0x004D291F, 0x004D2930,
              0x004D2941, 0x004D2952, 0x004D2960, 0x004D296E, 0x004D297C, 0x004D298A, 0x004D2995, 0x004D29A3, 0x004D29B1, 0x004D29C1, 0x004D29D2});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x2C0], stream[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::CElevatorHouse_Save(self, nullptr, stream); });
    }
}
