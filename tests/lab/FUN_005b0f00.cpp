// Differential test: FUN_005b0f00 (0x005B0F00) against the original code. Virtual slot 44 (this->vf44(a2, a3), RET 8) is mocked and returns either 0 (a quarter of the time) or a
// record block p: [p] = offset of the payload (from p+0xC), [p+8] = size. The payload is copied to dst (a separate block, or INSIDE the record block half of the time so the copy
// overlaps the record and the final re-read of [p+8] shows). EAX (0 or the size) is compared in full, with the call log and the post-state of every block.
#include "lab.h"
#include "../../src/engine/FUN_005b0f00.cpp"

namespace {
uint8_t* g_p = nullptr;
uint32_t __fastcall Slot44(void* self, void*, uint32_t a, uint32_t b) {
    lab::rec(44, self, a, b);
    const uint32_t r = lab::ret32();
    return (r & 3) == 0 ? 0u : (uint32_t)(uintptr_t)g_p;
}
} // namespace

LAB_TEST(0x005B0F00, 62, FUN_005b0f00) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x005B0F00;
    lab::MockVT vt;
    vt.set(44, (void*)&Slot44);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t rec[0x140];
    alignas(16) uint8_t dst[0x100];
    g_p = rec;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(rec, sizeof rec);
    sc.add(dst, sizeof dst);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, rec, sizeof rec);
        lab::fill(c.rng, dst, sizeof dst);
        lab::putp(self, 0, vt.slot);
        lab::put32(rec, 0, c.rng.below(0x20));
        lab::put32(rec, 8, c.rng.below(0x40));
        uint8_t* d = dst;
        if (c.rng.below(3) == 0) d = rec + (c.rng.below(2) ? c.rng.below(0x10) : c.rng.below(0x60));
        const uint32_t a = c.rng.u32(), b = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, d, a, b); }, [&] { return h2::impl::FUN_005b0f00(self, nullptr, d, a, b); });
    }
}
