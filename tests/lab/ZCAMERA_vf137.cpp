// Differential test: ZCAMERA_vf137 (0x00430BE0) against the original code.
#include "lab.h"
#include "../../src/engine/ZCAMERA_vf137.cpp"

LAB_TEST(0x00430BE0, 42, ZCAMERA_vf137) {
    typedef void*(__thiscall * Fn)(void*, void*);                   // EAX = out (the argument); the lab compares it by address (same buffers for both runs)
    const Fn original = (Fn)0x00430BE0;
    alignas(16) uint8_t self[0x1A0], buf[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(buf, sizeof buf);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, buf, sizeof buf);
        uint8_t* out = buf;
        switch (c.rng.below(6)) {                                  // output overlapping the source dwords: later reads see earlier stores
            case 0: out = self + 0x171; break;
            case 1: out = self + 0x16F; break;
            case 2: out = self + 0x175; break;
            case 3: out = self + 0x169; break;
            default: break;
        }
        lab::Both(c, sc, 0, [&] { return original(self, out); }, [&] { return h2::impl::ZCAMERA_vf137(self, nullptr, out); });
    }
}
