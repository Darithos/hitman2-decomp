// Differential test: FUN_005e8430 (0x005E8430, __thiscall, RET 4, argument p) against the original code: [this] = [p], [this+4] = p+4, EAX = p+4. p points at a mock block (also the case p == this,
// where the second store overwrites what the first read could see). Full EAX and both blocks compared.
#include "lab.h"
#include "../../src/engine/FUN_005e8430.cpp"

LAB_TEST(0x005E8430, 17, FUN_005e8430) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005E8430;
    alignas(16) uint8_t self[0x20], src[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(src, sizeof src);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, src, sizeof src);
        void* p = (i % 5 == 0) ? (void*)self : (void*)(src + 4 * (i % 6));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, p); }, [&] { return h2::impl::FUN_005e8430(self, nullptr, p); });
    }
}
