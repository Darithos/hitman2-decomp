// Differential test: ZActor_vf368 (0x00469F40) against the original code, including an output that overlaps the source dwords.
#include "lab.h"
#include "../../src/player/ZActor_vf368.cpp"

namespace {
// slot 34 logs the vector it is handed (a stack buffer the first time, `out` the second time) by value; both must be zero. Its result reaches EAX on the zero path
// (the second call), so it returns a scripted full 32-bit value (the first call's result is ignored by the function but consumes the same script).
uint32_t __fastcall Slot34(void* self, void*, const uint32_t* v) { lab::rec(34, self, v[0], v[1], v[2]); return lab::ret32(); }
} // namespace

LAB_TEST(0x00469F40, 120, ZActor_vf368) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);                // EAX = out (0x66F set) or the second vf34 result (compared in full)
    const Fn original = (Fn)0x00469F40;
    lab::MockVT vt;
    vt.set(34, (void*)&Slot34);
    alignas(16) uint8_t self[0x680], out[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(out, sizeof out);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, out, sizeof out);
        lab::putp(self, 0, vt.slot);
        if (c.rng.below(2) == 0) self[0x66F] = 0;
        uint8_t* o = out;                                          // a separate buffer, or one overlapping the source dwords (the copy is interleaved)
        if (c.rng.below(3) == 0) o = self + 0x57C + 4 * (int)c.rng.below(5) - 8;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, o); }, [&] { return h2::impl::ZActor_vf368(self, nullptr, o); });
    }
}
