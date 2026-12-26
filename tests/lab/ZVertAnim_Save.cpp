// Differential test: ZVertAnim_Save (0x004B8A40, __thiscall, one stack argument = the ZSaveGame stream, RET 4) against the original code. Direct callees, all __thiscall on the stream with one
// VALUE argument and RET 4, random full EAX: 0x0042BD80 (word, site 0x004B8A55), 0x0042BE00 (byte, sites 0x004B8A65 / 0x004B8A75 / 0x004B8A85 / 0x004B8A95 / 0x004B8AC5), 0x0042BDC0 (dword, sites
// 0x004B8AA7 / 0x004B8AB5 / 0x004B8AD0). The logged argument values show the zero extension of each word / byte; the upper 24 bits of the LAST result reach EAX (compared in full); post-state
// includes the cleared bit 6 of this+8.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZVertAnim_Save.cpp"

LAB_TEST(0x004B8A40, 156, ZVertAnim_Save) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004B8A40;
    lab::CallMocks cm;
    cm.mock(0x0042BD80, (void*)&lab::MockU32<0x0042BD80, uint32_t>::fn);
    cm.mock(0x0042BE00, (void*)&lab::MockU32<0x0042BE00, uint32_t>::fn);
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.sites({0x004B8A55, 0x004B8A65, 0x004B8A75, 0x004B8A85, 0x004B8A95, 0x004B8AA7, 0x004B8AB5, 0x004B8AC5, 0x004B8AD0});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t stream[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZVertAnim_Save(self, nullptr, stream); });
    }
}
