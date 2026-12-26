// Differential test: ZGEOM_vf005 (0x0043BBF0) against the original code. Lab v2: the two calls to 0x0042BDC0 (ZSaveGame operator<<, __thiscall, one stack arg, returns
// the save game pointer) are mocked; the mock returns a random 32-bit value so the "(EAX & 0xFFFFFF00) | 1" result is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZGEOM_vf005.cpp"

LAB_TEST(0x0043BBF0, 52, ZGEOM_vf005) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);                 // RET 4; EAX = (last call's EAX & 0xFFFFFF00) | 1
    const Fn original = (Fn)0x0043BBF0;
    lab::CallMocks cm;
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.sites({0x0043BBFE, 0x0043BC18});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40], sub[0x40], save[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(sub, sizeof sub);
    sc.add(save, sizeof save);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, sub, sizeof sub);
        lab::fill(c.rng, save, sizeof save);
        switch (i & 3) {
            case 0: lab::put32(self, 0x10, 0); break;                                // this->0x10 null
            case 1: lab::putp(self, 0x10, sub); lab::put32(sub, 0x18, 0); break;     // present, but its 0x18 field is 0
            default: lab::putp(self, 0x10, sub); if (lab::get32(sub, 0x18) == 0) lab::put32(sub, 0x18, 1); break;   // present and non-zero
        }
        if ((i & 15) == 7) lab::put32(self, 0x14, 0);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, save); },
                  [&] { return h2::impl::ZGEOM_vf005(self, nullptr, save); });
    }
}
