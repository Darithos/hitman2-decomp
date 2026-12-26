// Differential test: CCutSequenceSoundStartStop_Save (0x00495300, __thiscall, one stack argument = the ZSaveGame stream, RET 4) against the original code. Direct callees (mocked): 0x004FF520
// (RET 4, site 0x00495309; AL zero about a third of the time so the early exit is driven, junk in the upper bits) and 0x0042BDC0 (RET 4, ECX = the stream, argument = the dword VALUE read from
// this+off; eleven sites; random full EAX: the upper 24 bits of the LAST result reach the function's EAX). EAX is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/CCutSequenceSoundStartStop_Save.cpp"

namespace {
uint32_t __fastcall syb_5300_D4FF520(void* self, void*, uint32_t a) {
    lab::rec(0x004FF520, self, a);
    const uint32_t r = lab::ret32();
    return (r % 3u == 0u) ? (r & 0xFFFFFF00u) : r;
}
} // namespace

LAB_TEST(0x00495300, 185, CCutSequenceSoundStartStop_Save) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00495300;
    lab::CallMocks cm;
    cm.mock(0x004FF520, (void*)&syb_5300_D4FF520);
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.sites({0x00495309, 0x00495321, 0x0049532F, 0x0049533D, 0x0049534B, 0x00495359, 0x00495367, 0x00495375, 0x00495383, 0x00495391, 0x0049539F, 0x004953AD});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t stream[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::CCutSequenceSoundStartStop_Save(self, nullptr, stream); });
    }
}
