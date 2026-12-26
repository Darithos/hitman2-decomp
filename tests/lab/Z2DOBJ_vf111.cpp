// Differential test: Z2DOBJ_vf111 (0x0042C8A0). Reads the dword at [[arg+0xC]+0x23] (an unaligned field): equal to 0x0020000B copies byte [arg+0x18] to [this+0x18];
// then tail jmp (mocked at 0x0042C8BA) to 0x0043C870 with ECX = this and the one stack argument. The mock returns a full random EAX.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/Z2DOBJ_vf111.cpp"

LAB_TEST(0x0042C8A0, 31, Z2DOBJ_vf111) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0042C8A0;
    lab::CallMocks cm;
    cm.mock(0x0043C870, (void*)&lab::MockU32<0x0043C870, void*>::fn);
    cm.sites({0x0042C8BA});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t other[0x40];
    alignas(16) uint8_t tmpl[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(other, sizeof other);
    sc.add(tmpl, sizeof tmpl);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, other, sizeof other);
        lab::fill(c.rng, tmpl, sizeof tmpl);
        lab::putp(other, 0xC, tmpl);
        switch (c.rng.below(4)) {
        case 0: lab::put32(tmpl, 0x23, 0x0020000Bu); break;                       // match
        case 1: lab::put32(tmpl, 0x23, 0x0020000Au); break;                       // near misses
        case 2: lab::put32(tmpl, 0x23, 0x0120000Bu); break;
        default: break;                                                           // random
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, other); }, [&] { return h2::impl::Z2DOBJ_vf111(self, nullptr, other); });
    }
}
