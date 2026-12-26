// Differential test: ZDiscoMove_Save (0x004AE3C0, __thiscall, one stack argument = the stream, RET 4) against the original code. Direct callees, all __thiscall on the stream with one argument and RET 4,
// random full EAX: 0x0042BE80, 0x0042BE00, 0x0042BDC0 (sites 0x004AE3D7, 0x004AE3E2, 0x004AE3F0, 0x004AE3FE, 0x004AE40C, 0x004AE41A, 0x004AE428, 0x004AE438, 0x004AE446, 0x004AE454, 0x004AE462). The logged arguments show the pointers this+off or the zero-extended values; the upper 24 bits of the LAST result reach EAX
// (compared in full); the post-state includes the cleared bit 6 of this+8.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZDiscoMove_Save.cpp"

LAB_TEST(0x004AE3C0, 174, ZDiscoMove_Save) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004AE3C0;
    lab::CallMocks cm;
    cm.mock(0x0042BE80, (void*)&lab::MockU32<0x0042BE80, uint32_t>::fn);
    cm.mock(0x0042BE00, (void*)&lab::MockU32<0x0042BE00, uint32_t>::fn);
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.sites({0x004AE3D7, 0x004AE3E2, 0x004AE3F0, 0x004AE3FE, 0x004AE40C, 0x004AE41A, 0x004AE428, 0x004AE438, 0x004AE446, 0x004AE454, 0x004AE462});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t stream[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZDiscoMove_Save(self, nullptr, stream); });
    }
}
