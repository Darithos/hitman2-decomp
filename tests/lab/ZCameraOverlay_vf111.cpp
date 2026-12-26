// Differential test: ZCameraOverlay_vf111 (0x00448020) against the original code, including a destination that overlaps the source.
#include "lab.h"
#include "../../src/engine/ZCameraOverlay_vf111.cpp"

namespace {
// vf115: its FULL result reaches EAX on the early exit (TEST AL,AL / JZ keeps the callee's EAX): scripted 32-bit value, AL == 0 about half of the time, junk in the upper bytes.
uint32_t __fastcall Slot115(void* self, void*, uint32_t a) {
    lab::rec(115, self, a);
    const uint32_t r = lab::ret32();
    return (r & 0x100u) ? (r & 0xFFFFFF00u) : (r | 1u);
}
} // namespace

LAB_TEST(0x00448020, 192, ZCameraOverlay_vf111) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*);           // EAX = the vf115 result (AL == 0) or src->0x9C (copy path); compared in full
    const Fn original = (Fn)0x00448020;
    lab::MockVT vt;
    vt.set(115, (void*)&Slot115);
    alignas(16) uint8_t buf[0x400];
    lab::Scene sc;
    sc.add(buf, sizeof buf);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, buf, sizeof buf);
        uint8_t* src = buf;
        lab::putp(src, 0, vt.slot);
        uint8_t* self = buf + 0x200;                               // a separate destination ...
        const uint32_t m = c.rng.below(8);
        if (m == 0) self = buf + 4;                                // ... or one overlapping the source (the copy is interleaved)
        else if (m == 1) self = buf;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, src); }, [&] { return h2::impl::ZCameraOverlay_vf111(self, nullptr, src); });
    }
}
