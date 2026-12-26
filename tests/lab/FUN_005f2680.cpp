// Differential test: FUN_005f2680 (0x005F2680) against the original code: `mov al,[esp+4] ; mov [ecx+0xA279],al ; ret 4` (__thiscall, one stack argument, only its low byte is read). Only AL is written:
// EAX = (entry EAX & 0xFFFFFF00) | (a1 & 0xFF), so the original is called through lab::EaxThunk with a random entry EAX (also passed as `entryEax`) and all 32 bits are compared; the byte at this+0xA279
// (and its neighbours) is part of the post-state compare.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005f2680.cpp"

LAB_TEST(0x005F2680, 13, FUN_005f2680) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x005F2680);
    const Fn original = th.as<Fn>();
    static uint8_t self[0xA290];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self + 0xA270, 0x20);
        const uint32_t a1 = c.rng.u32();
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::FUN_005f2680(self, k, a1); });
    }
}
