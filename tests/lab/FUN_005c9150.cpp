// Differential test: FUN_005c9150 (0x005C9150, copy this+4/+8/+0xC to *out, return out) against the original code. __thiscall, one stack argument (RET 4); EAX = out in full. out is a separate block in most
// cases and, in some, aliases the object itself (out = this+4, this+8, this+0) so the order of the three read/store pairs is observable.
#include "lab.h"
#include "../../src/engine/FUN_005c9150.cpp"

LAB_TEST(0x005C9150, 24, FUN_005c9150) {
    typedef void*(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005C9150;
    alignas(16) uint8_t self[0x30];
    alignas(16) uint8_t out[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(out, sizeof out);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, out, sizeof out);
        void* o = out;
        switch (c.rng.below(8)) {
            case 0: o = self; break;
            case 1: o = self + 4; break;
            case 2: o = self + 8; break;
            case 3: o = self + 0xC; break;
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, o); }, [&] { return h2::impl::FUN_005c9150(self, nullptr, o); });
    }
}
