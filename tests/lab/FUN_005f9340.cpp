// Differential test: FUN_005f9340 (0x005F9340) against the original code (__thiscall, no argument, plain RET): `xor eax,eax ; [ecx+0x810]=eax ; [ecx+0x80c]=eax ; ret`. EAX = 0 in full (the
// original is entered with a random junk EAX through lab::EaxThunk: a function that left EAX alone would fail); both dwords are compared in the post-state.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005f9340.cpp"

LAB_TEST(0x005F9340, 15, FUN_005f9340) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x005F9340);
    const Fn original = th.as<Fn>();
    static uint8_t self[0x830];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        th.set(c.rng.u32());
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005f9340(self, nullptr); });
    }
}
