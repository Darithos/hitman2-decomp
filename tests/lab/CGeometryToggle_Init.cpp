// Differential test: CGeometryToggle_Init (0x004D49B0, __thiscall, two stack arguments, RET 8; the first is not used) against the original code. The two DBREAD calls (0x005C10C0, __thiscall,
// one stack argument, RET 4) are mocked and log ECX = the stream and the argument this+0x72 / this+0x11E. EAX = the second call's result, compared in full; the block is not written.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/CGeometryToggle_Init.cpp"

LAB_TEST(0x004D49B0, 38, CGeometryToggle_Init) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, void*);
    const Fn original = (Fn)0x004D49B0;
    lab::CallMocks cm;
    cm.mock(0x005C10C0, (void*)&lab::MockU32<0x005C10C0, uint32_t>::fn);
    cm.sites({0x004D49BE, 0x004D49CC});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x200], geom[0x20], stream[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(geom, sizeof geom);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, geom, sizeof geom);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, geom, stream); }, [&] { return h2::impl::CGeometryToggle_Init(self, nullptr, geom, stream); });
    }
}
