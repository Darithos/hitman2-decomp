// Differential test: CElevatorHouse_Load (0x004D29E0) against the original code. __thiscall, one stack argument (the stream), RET 4.
// Direct callees (all __thiscall on the stream, one destination-pointer argument, RET 4, read from their asm): 0x0042BDE0, 0x0042BDA0, 0x0042BE20, 0x0042BEA0, 0x0042C010.
// The mocks log ECX and the pointer and write a scripted dword through it (so a wrong pointer shows in the post-state) and return a scripted full EAX; the full EAX
// ((last result & ~0xFF) | 1) is compared. Byte / word destinations get a dword written: the overlap with the next field is the same in both runs.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/CElevatorHouse_Load.cpp"

namespace {
template <uint32_t A>
uint32_t __fastcall CElevatorHouse_Load_M(void* self, void*, void* dst) {
    lab::rec(A, self, dst);
    lab::put32(dst, 0, lab::ret32());
    return lab::ret32();
}
}

LAB_TEST(0x004D29E0, 337, CElevatorHouse_Load) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004D29E0;
    lab::CallMocks cm;
    cm.mock(0x0042BDE0, (void*)&CElevatorHouse_Load_M<0x0042BDE0>);
    cm.mock(0x0042BDA0, (void*)&CElevatorHouse_Load_M<0x0042BDA0>);
    cm.mock(0x0042BE20, (void*)&CElevatorHouse_Load_M<0x0042BE20>);
    cm.mock(0x0042BEA0, (void*)&CElevatorHouse_Load_M<0x0042BEA0>);
    cm.mock(0x0042C010, (void*)&CElevatorHouse_Load_M<0x0042C010>);
    cm.sites({0x004D29F7, 0x004D2A02, 0x004D2A10, 0x004D2A1E, 0x004D2A2C, 0x004D2A3A, 0x004D2A48, 0x004D2A56, 0x004D2A64, 0x004D2A72, 0x004D2A80, 0x004D2A8E,
              0x004D2A9C, 0x004D2AAA, 0x004D2AB8, 0x004D2AC6, 0x004D2AD4, 0x004D2AE2, 0x004D2AED, 0x004D2AFB, 0x004D2B09, 0x004D2B17, 0x004D2B25});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x2C0], stream[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::CElevatorHouse_Load(self, nullptr, stream); });
    }
}
