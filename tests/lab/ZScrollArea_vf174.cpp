// Differential test: ZScrollArea_vf174 (0x004C28A0) against the original code. Signalling-NaN inputs are excluded (see specialF32q in lab.h).
#include "lab.h"
#include "../../src/engine/ZScrollArea_vf174.cpp"

LAB_TEST(0x004C28A0, 63, ZScrollArea_vf174) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, void*);
    const Fn original = (Fn)0x004C28A0;
    alignas(16) uint8_t self[0xC0], out[0x10], scratch[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(out, sizeof out);
    sc.add(scratch, sizeof scratch);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, out, sizeof out);
        lab::fill(c.rng, scratch, sizeof scratch);
        switch (c.rng.below(3)) {
            case 0: lab::putF(self, 0xB0, c.rng.f(-100.0f, 100.0f)); lab::putF(self, 0xB4, c.rng.f(-100.0f, 100.0f)); break;
            case 1: lab::put32(self, 0xB0, lab::specialF32q(c.rng)); lab::put32(self, 0xB4, lab::specialF32q(c.rng)); break;
            default: break;
        }
        lab::quietF32(self, 0xB0);
        lab::quietF32(self, 0xB4);
        uint8_t* o = out;
        uint8_t* s = scratch;
        switch (c.rng.below(8)) {                                  // overlapping buffers: later loads see earlier stores
            case 0: o = scratch; break;
            case 1: o = scratch + 4; break;
            case 2: o = scratch - 4; break;
            case 3: s = self + 0xB0; break;
            case 4: s = self + 0xB4 - 4; break;
            default: break;
        }
        lab::Both(c, sc, 0, [&] { return original(self, o, s); }, [&] { return h2::impl::ZScrollArea_vf174(self, nullptr, o, s); });
    }
}
