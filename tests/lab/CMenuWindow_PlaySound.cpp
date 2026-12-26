// Differential test: CMenuWindow_PlaySound (0x0054C760, __thiscall, one argument, RET 4, ends in a tail jump to 0x00441300) against the original code. Global g_pSysInterface (0x006A8C64) points
// into an arena (sys block 0x2000 bytes, engine block 0x2000 bytes at [sys+0x98]; this is a separate block). Cases: [sys+0x189C] == 0, this[0x96] == 0, the time difference [sys+0x28] -
// this[0x82] at the boundaries 9/10/11/12, negative, 0, signed overflow and random; the stored time and EAX on every path (0, the masked pointer value, sys+0x28, the tail callee's result).
// The tail jump site 0x0054C7B1 is mocked (0x00441300: __thiscall-shaped, one stack argument, RET 4); its ECX = engine[0xAD8] is logged.
#include "lab.h"
#include "callmock.h"
#include "../../src/ui/CMenuWindow_PlaySound.cpp"

LAB_TEST(0x0054C760, 89, CMenuWindow_PlaySound) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0054C760;
    alignas(16) static uint8_t sysBlk[0x2000];
    alignas(16) static uint8_t engBlk[0x2000];
    alignas(16) uint8_t self[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(engBlk, sizeof engBlk);
    sc.globalPtr(0x006A8C64, sysBlk, sizeof sysBlk);
    lab::CallMocks cm;
    cm.mock(0x00441300, (void*)&lab::MockU32<0x00441300, uint32_t>::fn);
    cm.sites({0x0054C7B1});
    if (!cm.ok()) c.fail("call mock setup failed");
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, sysBlk, sizeof sysBlk);
        lab::fill(c.rng, engBlk, sizeof engBlk);
        lab::putp(sysBlk, 0x98, engBlk);
        if (c.rng.below(5) == 0) lab::put32(sysBlk, 0x189C, 0);
        else if (c.rng.below(3) == 0) lab::put32(sysBlk, 0x189C, c.rng.u32() & 0xFFFFFF00u);   // only the high bytes set
        if (c.rng.below(4) == 0) self[0x96] = 0;
        const uint32_t now = lab::get32(sysBlk, 0x28);
        uint32_t last;
        switch (c.rng.below(9)) {
            case 0: last = now - 9u; break;
            case 1: last = now - 10u; break;
            case 2: last = now - 11u; break;
            case 3: last = now - 12u; break;
            case 4: last = now; break;
            case 5: last = now + 1u; break;
            case 6: last = now - 0x7FFFFFFFu; break;                  // difference 0x7FFFFFFF
            case 7: last = now + 0x80000000u; break;                  // difference 0x80000000 (signed overflow case)
            default: last = c.rng.u32(); break;
        }
        lab::put32(self, 0x82, last);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::CMenuWindow_PlaySound(self, nullptr, a1); });
    }
}
