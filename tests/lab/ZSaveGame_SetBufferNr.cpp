// Differential test: ZSaveGame_SetBufferNr (0x0042AD80), RET 4: `mov eax,[esp+4]; inc eax; mov [esp+4],eax; jmp 0x0042AD90` (tail call, E9 site 0x0042AD89).
//   0x0042AD90 (ForceBufferNr)  __thiscall(this, nr + 1), RET 4; starts with `mov eax,fs:[0]` so EAX is always written: MockU32 with one argument (random full EAX).
//   nr includes 0xFFFFFFFF (wraps to 0) and 0x7FFFFFFF.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZSaveGame_SetBufferNr.cpp"

LAB_TEST(0x0042AD80, 14, ZSaveGame_SetBufferNr) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0042AD80;
    lab::CallMocks cm;
    cm.mock(0x0042AD90, (void*)&lab::MockU32<0x0042AD90, uint32_t>::fn);
    cm.sites({0x0042AD89});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    static const uint32_t special[] = {0u, 1u, 0x7FFFFFFFu, 0x80000000u, 0xFFFFFFFEu, 0xFFFFFFFFu};
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t nr = c.rng.below(3) == 0 ? special[c.rng.below(6)] : c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, nr); }, [&] { return h2::impl::ZSaveGame_SetBufferNr(self, nullptr, nr); });
    }
}
