// Differential test: ZGeomSpawn_Save (0x004B4FF0, __thiscall, one stack argument = the stream, RET 4) against the original code. Direct callees, all __thiscall on the stream with one argument and RET 4,
// random full EAX: 0x0042BDC0, 0x0042BE00 (sites 0x004B500E, 0x004B5020, 0x004B5030, 0x004B5040, 0x004B5050, 0x004B5060, 0x004B5070, 0x004B5080). The logged arguments show the pointers this+off or the zero-extended values; the upper 24 bits of the LAST result reach EAX
// (compared in full); the post-state includes the cleared bit 6 of this+8.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZGeomSpawn_Save.cpp"

LAB_TEST(0x004B4FF0, 156, ZGeomSpawn_Save) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004B4FF0;
    lab::CallMocks cm;
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.mock(0x0042BE00, (void*)&lab::MockU32<0x0042BE00, uint32_t>::fn);
    cm.sites({0x004B500E, 0x004B5020, 0x004B5030, 0x004B5040, 0x004B5050, 0x004B5060, 0x004B5070, 0x004B5080});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t stream[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZGeomSpawn_Save(self, nullptr, stream); });
    }
}
