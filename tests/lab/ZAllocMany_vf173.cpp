// Differential test: ZAllocMany_vf173 (0x004606E0) against the original code. Mocks: vtable slot 9 of the object (result = a full random EAX that the original pushes as
// the argument of 0x00460590), and the two direct calls 0x00460590 (__thiscall, one stack dword) and 0x0042BDE0 (__thiscall on the stream, one stack dword = the ADDRESS
// this+0x7C, RET 4). The result is (0x0042BDE0 EAX & 0xFFFFFF00) | 1: the full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZAllocMany_vf173.cpp"

LAB_TEST(0x004606E0, 44, ZAllocMany_vf173) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);                              // RET 4; EAX = (callee EAX & ~0xFF) | 1
    const Fn original = (Fn)0x004606E0;
    lab::MockVT vt;
    vt.set(9, (void*)&lab::MockU32<9>::fn);                                       // its full EAX is passed on to 0x00460590
    lab::CallMocks cm;
    cm.mock(0x00460590, (void*)&lab::MockU32<0x00460590, uint32_t>::fn);
    cm.mock(0x0042BDE0, (void*)&lab::MockU32<0x0042BDE0, uint32_t>::fn);
    cm.sites({0x004606F4, 0x00460701});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t stream[2][0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream[0], sizeof stream[0]);
    sc.add(stream[1], sizeof stream[1]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream[0], sizeof stream[0]);
        lab::fill(c.rng, stream[1], sizeof stream[1]);
        lab::putp(self, 0, vt.slot);
        if (i & 1) lab::put32(self, 8, (i & 2) ? 0xFFFFFFFFu : 0x00000040u);                // flag word: all bits set / only bit 6
        void* const st = stream[(i >> 2) & 1];
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, st); }, [&] { return h2::impl::ZAllocMany_vf173(self, nullptr, st); });
    }
}
