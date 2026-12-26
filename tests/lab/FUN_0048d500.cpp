// Differential test: FUN_0048d500 (0x0048D500, __thiscall, one stack argument = the ZSaveGame stream, RET 4) against the original code. Direct callees, all __thiscall on the stream with one
// VALUE argument and RET 4, random full EAX: 0x0042BDC0 (dword, sites 0x0048D517 / 0x0048D522), 0x0042BD80 (word, sites 0x0048D530 / 0x0048D53E), 0x0042BE00 (byte, five sites 0x0048D54B ..
// 0x0048D588). The logged argument values show the zero extension of each word / byte; the upper 24 bits of the LAST result reach EAX (compared in full); the post-state includes the cleared
// bit 6 of this+8.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0048d500.cpp"

LAB_TEST(0x0048D500, 148, FUN_0048d500) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0048D500;
    lab::CallMocks cm;
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.mock(0x0042BD80, (void*)&lab::MockU32<0x0042BD80, uint32_t>::fn);
    cm.mock(0x0042BE00, (void*)&lab::MockU32<0x0042BE00, uint32_t>::fn);
    cm.sites({0x0048D517, 0x0048D522, 0x0048D530, 0x0048D53E, 0x0048D54B, 0x0048D55B, 0x0048D56B, 0x0048D57B, 0x0048D588});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t stream[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::FUN_0048d500(self, nullptr, stream); });
    }
}
