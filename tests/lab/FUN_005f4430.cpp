// Differential test: FUN_005f4430 (0x005F4430) against the original code (__thiscall, one stack argument, RET 4): `mov al,[esp+4] ; mov [ecx+0xa273],al ; ret 4`. Only AL is written, so
// EAX = (entry EAX & 0xFFFFFF00) | (a1 & 0xFF): the original is called through lab::EaxThunk with a random entry EAX (also passed as `entryEax`), all 32 bits compared; the byte at +0xA273 is
// compared in the post-state (the other three bytes of the argument must not leak anywhere).
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005f4430.cpp"

LAB_TEST(0x005F4430, 13, FUN_005f4430) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x005F4430);
    const Fn original = th.as<Fn>();
    static uint8_t self[0xA290];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t k = c.rng.u32();
        const uint32_t a = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_005f4430(self, k, a); });
    }
}
