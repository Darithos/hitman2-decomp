// Differential test: ZWINDOWS_vf176 (0x004BD200) against the original code (only AL of the result is compared); a1 around the signed 0x10000 boundary.
#include "lab.h"
#include "../../src/ui/ZWINDOWS_vf176.cpp"

namespace {
// slot 178 gets the record (its slots 0 and 4 are unset: the mock fills them, and logs slots 1..3); slot 177 logs the first four by value
uint32_t __fastcall Slot178(void* self, void*, uint32_t* rec) {
    lab::rec(178, self, rec[1], rec[2], rec[3]);
    rec[0] = lab::ret32();
    rec[4] = lab::ret32();                                         // the real callee also touches the dword at +0x10 (vf178 tests msg byte 0x10): the original's frame
                                                                   // is 5 dwords, so a 4-dword local here overwrites the stack cookie (crashed the game, 2026-10-10)
    const uint32_t r = lab::ret32();
    return (r & 1) ? (r | 2) : (r & 0xFFFFFF00u);                  // AL zero about half of the time
}
uint32_t __fastcall Slot177(void* self, void*, const uint32_t* rec, uint32_t d) {
    lab::rec(177, self, rec[0], rec[1], rec[2], rec[3], d);
    const uint32_t r = lab::ret32();
    return (r & 1) ? (r | 2) : (r & 0xFFFFFF00u);
}
} // namespace

LAB_TEST(0x004BD200, 109, ZWINDOWS_vf176) {
    typedef uint32_t(__thiscall * Fn)(void*, int32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x004BD200;
    lab::MockVT vt;
    vt.set(178, (void*)&Slot178);
    vt.set(177, (void*)&Slot177);
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        const uint32_t k = c.rng.below(6);
        const int32_t a1 = (k == 0) ? (int32_t)c.rng.u32() : (k == 1) ? 0x10000 : (k == 2) ? 0xFFFF : (k == 3) ? -(int32_t)c.rng.below(100) : (int32_t)c.rng.below(0x20000);
        const uint32_t a2 = c.rng.u32(), a3 = c.rng.u32();
        const uint32_t d = (c.rng.below(4) == 0) ? 0u : c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3, d); }, [&] { return h2::impl::ZWINDOWS_vf176(self, nullptr, a1, a2, a3, d); }, 0xFFu);
    }
}
