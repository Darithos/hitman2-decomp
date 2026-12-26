// Differential test: FUN_00495ea0 (0x00495EA0) against the original code. __thiscall with one stack argument (a1 = an object pointer, RET 4). Mocked callees, all __thiscall RET 4 and logging ECX + the
// argument: 0x00493F70(this, a1) at 0x00495EA9 (MockBool: AL = 0/1, upper EAX bits junk: the AL == 0 path returns the callee's EAX in full), 0x0042BDE0(a1, this+0x7A) at 0x00495EBD and
// 0x0042BE20(a1, this+0x96) at 0x00495ECB (full-EAX results; the function returns (r & ~0xFF) | 1 from the last one).
// Not driven with the real callees: the real 0x00493F70 always returns AL = 1, so its AL == 0 path is dead in the game (callee-EAX rule: see the source header).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00495ea0.cpp"

LAB_TEST(0x00495EA0, 55, FUN_00495ea0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00495EA0;
    lab::CallMocks cm;
    cm.mock(0x00493F70, (void*)&lab::MockBool<0x00493F70, uint32_t>::fn);
    cm.mock(0x0042BDE0, (void*)&lab::MockU32<0x0042BDE0, uint32_t>::fn);
    cm.mock(0x0042BE20, (void*)&lab::MockU32<0x0042BE20, uint32_t>::fn);
    cm.sites({0x00495EA9, 0x00495EBD, 0x00495ECB});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t other[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(other, sizeof other);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, other, sizeof other);
        void* a1 = (c.rng.below(4) == 0) ? (void*)(uintptr_t)c.rng.u32() : (void*)other;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); },
                                      [&] { return h2::impl::FUN_00495ea0(self, nullptr, a1); });
    }
}
