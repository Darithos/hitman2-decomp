// Differential test: ZSoundClock_Load (0x004A61B0). __thiscall, one stack argument (the stream), RET 4. Calls virtual slot 9 of its own vtable (vtable 0x0064D568; no argument, result in EAX),
// 0x004A60F0 (ECX = this, one stack argument, RET 4; site 0x004A61C4) and operator>> 0x0042BDE0 three times (sites 0x004A61E2, 0x004A61E9, 0x004A61F0; ECX = receiver, one stack argument, RET 4):
// the 2nd and 3rd receivers are the previous call's result, so the mock result is random and the log shows the receiver. EAX = (result of the 3rd call & ~0xFF) | 1.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZSoundClock_Load.cpp"

LAB_TEST(0x004A61B0, 75, ZSoundClock_Load) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004A61B0;
    lab::CallMocks cm;
    cm.mock(0x004A60F0, (void*)&lab::MockU32<0x004A60F0, uint32_t>::fn);
    cm.mock(0x0042BDE0, (void*)&lab::MockU32<0x0042BDE0, uint32_t>::fn);
    cm.sites({0x004A61C4, 0x004A61E2, 0x004A61E9, 0x004A61F0});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x240];
    alignas(16) uint8_t stream[0x40];
    lab::MockVT vt;
    vt.set(9, (void*)&lab::MockU32<9>::fn);                  // vtable 0x0064D568 slot 9 (+0x24): no stack argument
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);

    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::putp(self, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(),
                  [&] { return original(self, stream); },
                  [&] { return h2::impl::ZSoundClock_Load(self, nullptr, stream); });
    }
}
