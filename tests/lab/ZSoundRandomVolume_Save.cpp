// Differential test: ZSoundRandomVolume_Save (0x004A4260, __thiscall, one stack argument = the ZSaveGame stream, RET 4) against the original code. The stream operators are __thiscall on the stream with one stack argument (a dword / zero-extended byte VALUE), RET 4, random full EAX (the mock logs the stream and the value). The upper 24 bits of the LAST result reach EAX (mov al,1); the post-state includes the cleared bit 6 of this+8.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZSoundRandomVolume_Save.cpp"


LAB_TEST(0x004A4260, 214, ZSoundRandomVolume_Save) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004A4260;
    lab::CallMocks cm;
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.mock(0x0042BE00, (void*)&lab::MockU32<0x0042BE00, uint32_t>::fn);
    cm.sites({0x004A4277, 0x004A4282, 0x004A4290, 0x004A429B, 0x004A42A6, 0x004A42B4, 0x004A42C2, 0x004A42D0, 0x004A42DE, 0x004A42EC, 0x004A42FA, 0x004A4308, 0x004A431A, 0x004A432A});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t stream[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZSoundRandomVolume_Save(self, nullptr, stream); });
    }
}
