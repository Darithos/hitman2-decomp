// Differential test: CClothBundle_Save (0x004CBC80, __thiscall, one stack argument = the save stream, RET 4; EAX = (last call's EAX & 0xFFFFFF00) | 1) against the original code.
//  * 0x0042BDC0 and 0x0042BF00 are __thiscall callees on the STREAM (ECX = stream), one stack argument each, RET 4: MockU32 (logs ECX and the argument; the last result is random and shows in the
//    upper 24 bits of EAX). The id [this+0x74] and the string pointer [this+0x7C] are random dwords (the string pointer is only passed on, never dereferenced by the original);
//  * [this+8] has bit 6 cleared by the function: compared through the post-state (random flags, also with bit 6 set and clear).
#include "lab.h"
#include "callmock.h"
#include "../../src/game/CClothBundle_Save.cpp"

LAB_TEST(0x004CBC80, 46, CClothBundle_Save) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004CBC80;
    lab::CallMocks cm;
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.mock(0x0042BF00, (void*)&lab::MockU32<0x0042BF00, uint32_t>::fn);
    cm.sites({0x004CBC97, 0x004CBCA2});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x90], stream[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        if (c.rng.below(3) == 0) lab::put32(self, 8, lab::get32(self, 8) | 0x40u);
        if (c.rng.below(3) == 0) lab::put32(self, 8, lab::get32(self, 8) & ~0x40u);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::CClothBundle_Save(self, nullptr, stream); });
    }
}
