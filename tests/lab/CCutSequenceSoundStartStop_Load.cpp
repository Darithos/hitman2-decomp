// Differential test: CCutSequenceSoundStartStop_Load (0x00495240, __thiscall, one stack argument = the ZLoadGame stream, RET 4) against the original code. Direct callees (mocked): 0x00493F70
// (RET 4, site 0x00495249; AL zero about a third of the time so the early exit is driven, junk in the upper bits) and 0x0042BDE0 (RET 4, ECX = the stream, argument = the destination pointer;
// eleven sites; random full EAX: the upper 24 bits of the LAST result reach the function's EAX). EAX is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/CCutSequenceSoundStartStop_Load.cpp"

namespace {
uint32_t __fastcall syb_5240_D3F70(void* self, void*, uint32_t a) {
    lab::rec(0x00493F70, self, a);
    const uint32_t r = lab::ret32();
    return (r % 3u == 0u) ? (r & 0xFFFFFF00u) : r;
}
} // namespace

LAB_TEST(0x00495240, 181, CCutSequenceSoundStartStop_Load) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00495240;
    lab::CallMocks cm;
    cm.mock(0x00493F70, (void*)&syb_5240_D3F70);
    cm.mock(0x0042BDE0, (void*)&lab::MockU32<0x0042BDE0, uint32_t>::fn);
    cm.sites({0x00495249, 0x0049525D, 0x0049526B, 0x00495279, 0x00495287, 0x00495295, 0x004952A3, 0x004952B1, 0x004952BF, 0x004952CD, 0x004952DB, 0x004952E9});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t stream[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::CCutSequenceSoundStartStop_Load(self, nullptr, stream); });
    }
}
