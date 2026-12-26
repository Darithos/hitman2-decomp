// Differential test: ZPlayer_vf211 (0x0045EBE0) against the original code. Signalling-NaN inputs are excluded (see specialF32q in lab.h).
#include "lab.h"
#include "../../src/player/ZPlayer_vf211.cpp"

namespace {
// slot 355: the local vector lives on the caller's stack, so its three dwords are logged by value
uint32_t __fastcall Slot355(void* self, void*, uint32_t a, const uint32_t* v) { lab::rec(355, self, a, v[0], v[1], v[2]); return lab::ret32(); }   // its EAX is the result of vf211
} // namespace

LAB_TEST(0x0045EBE0, 57, ZPlayer_vf211) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, const void*);
    const Fn original = (Fn)0x0045EBE0;
    lab::MockVT vt;
    vt.set(355, (void*)&Slot355);
    alignas(16) uint8_t self[0x5C0], p[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(p, sizeof p);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, p, sizeof p);                             // x and z are copied as raw dwords, any bits are fine
        lab::putp(self, 0, vt.slot);
        if (c.rng.below(2) == 0) {                                 // ordinary values for y and the added float ...
            lab::putF(p, 4, c.rng.f(-1000.0f, 1000.0f));
            lab::putF(self, 0x59D, c.rng.f(-1000.0f, 1000.0f));
        } else {                                                   // ... or NaN / Inf / zeros / denormals (quiet NaNs only)
            lab::put32(p, 4, lab::specialF32q(c.rng));
            lab::put32(self, 0x59D, lab::specialF32q(c.rng));
        }
        lab::quietF32(p, 4);
        lab::quietF32(self, 0x59D);
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, p); }, [&] { return h2::impl::ZPlayer_vf211(self, nullptr, a, p); });
    }
}
