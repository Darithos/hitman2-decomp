// Differential test: FUN_005e5f20 (0x005E5F20) against the original code (__thiscall, one argument, RET 4): [this] = [src] ; return this. The source is another block or `this`
// itself (self assignment). Full EAX (= this) and the written dword compared.
#include "lab.h"
#include "../../src/engine/FUN_005e5f20.cpp"

LAB_TEST(0x005E5F20, 13, FUN_005e5f20) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*);
    const Fn original = (Fn)0x005E5F20;
    alignas(16) uint8_t self[0x20], src[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(src, sizeof src);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, src, sizeof src);
        const void* s = (c.rng.below(5) == 0) ? (const void*)self : (const void*)src;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, s); }, [&] { return h2::impl::FUN_005e5f20(self, nullptr, s); });
    }
}
