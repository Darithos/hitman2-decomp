// Differential test: ZFollowGeom::Save (0x0049BC40) against the original code. The callee 0x0042BE80 (__thiscall on the stream, one stack argument = this+0x76, RET 4) is mocked
// at its call site 0x0049BC4C with a random full EAX; EAX = (r & 0xFFFFFF00) | 1 is compared in full, flag 0x40 of [this+8] must be cleared.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZFollowGeom_Save.cpp"

LAB_TEST(0x0049BC40, 22, ZFollowGeom_Save) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0049BC40;
    lab::CallMocks cm;
    cm.mock(0x0042BE80, (void*)&lab::MockU32<0x0042BE80, uint32_t>::fn);
    cm.sites({0x0049BC4C});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x90];
    alignas(16) uint8_t stream[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZFollowGeom_Save(self, nullptr, stream); });
    }
}
