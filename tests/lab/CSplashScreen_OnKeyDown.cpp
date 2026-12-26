// Differential test: CSplashScreen_OnKeyDown (0x0054E810, __thiscall, one ignored stack argument, RET 4) against the original code. Only AL is written (`xor al,al`): EAX = entry EAX & 0xFFFFFF00,
// so the original is called through lab::EaxThunk with a random entry EAX (also passed as `entryEax`) and all 32 bits are compared; the dword at +0x150 must become 0xBF800000.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/CSplashScreen_OnKeyDown.cpp"

LAB_TEST(0x0054E810, 15, CSplashScreen_OnKeyDown) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x0054E810);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x180];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t k = c.rng.u32();
        const uint32_t key = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, key); }, [&] { return h2::impl::CSplashScreen_OnKeyDown(self, k, key); });
    }
}
