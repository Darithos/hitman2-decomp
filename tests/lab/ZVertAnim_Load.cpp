// Differential test: ZVertAnim_Load (0x004B8AE0, __thiscall, one stack argument = the ZLoadGame stream, RET 4) against the original code. Direct callees, all __thiscall on the stream with
// one pointer argument (this + offset) and RET 4, random full EAX: 0x0042BDA0 (site 0x004B8AF7), 0x0042BE20 (sites 0x004B8B05 / 0x004B8B13 / 0x004B8B21 / 0x004B8B2F / 0x004B8B59), 0x0042BDE0
// (sites 0x004B8B3D / 0x004B8B4B / 0x004B8B64). The upper 24 bits of the LAST result reach EAX (compared in full); post-state includes the cleared bit 6 of this+8.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZVertAnim_Load.cpp"

LAB_TEST(0x004B8AE0, 144, ZVertAnim_Load) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004B8AE0;
    lab::CallMocks cm;
    cm.mock(0x0042BDA0, (void*)&lab::MockU32<0x0042BDA0, uint32_t>::fn);
    cm.mock(0x0042BE20, (void*)&lab::MockU32<0x0042BE20, uint32_t>::fn);
    cm.mock(0x0042BDE0, (void*)&lab::MockU32<0x0042BDE0, uint32_t>::fn);
    cm.sites({0x004B8AF7, 0x004B8B05, 0x004B8B13, 0x004B8B21, 0x004B8B2F, 0x004B8B3D, 0x004B8B4B, 0x004B8B59, 0x004B8B64});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t stream[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZVertAnim_Load(self, nullptr, stream); });
    }
}
