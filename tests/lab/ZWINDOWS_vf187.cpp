// Differential test: ZWINDOWS_vf187 (0x004BD850) against the original code. EAX = the `out` argument (same buffer for both runs, so compared by value).
#include "lab.h"
#include "../../src/ui/ZWINDOWS_vf187.cpp"

LAB_TEST(0x004BD850, 18, ZWINDOWS_vf187) {
    typedef void*(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004BD850;
    alignas(16) uint8_t self[0x90], buf[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(buf, sizeof buf);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, buf, sizeof buf);
        uint8_t* out = buf;
        switch (c.rng.below(6)) {                                  // output overlapping the object: the second read sees the first store
            case 0: out = self + 0x74; break;
            case 1: out = self + 0x6C; break;
            case 2: out = self + 0x70; break;
            case 3: out = self + 0x72; break;
            default: break;
        }
        lab::Both(c, sc, 0, [&] { return original(self, out); }, [&] { return h2::impl::ZWINDOWS_vf187(self, nullptr, out); });
    }
}
