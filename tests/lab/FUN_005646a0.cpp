// Differential test: FUN_005646a0 (0x005646A0, __thiscall(unused), RET 4) against the original: `p = [this+0x14] ; [p+0x12F] = 0 ; return p`. The object at
// this+0x14 is a random 0x140-byte block (the cleared dword is compared in the post-state); EAX (the pointer) compared in full; the argument is random.
#include "lab.h"
#include "../../src/engine/FUN_005646a0.cpp"

LAB_TEST(0x005646A0, 16, FUN_005646a0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005646A0;
    alignas(16) uint8_t self[0x20], obj[0x140];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(self, 0x14, obj);
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_005646a0(self, nullptr, a); });
    }
}
