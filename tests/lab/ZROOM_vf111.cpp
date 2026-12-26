// Differential test: ZROOM_vf111 (0x0044EE20) against the original code. Lab v2: the vtable slot 115 of the other object (only AL of its result is tested; the upper bits are
// random junk or zero) and the direct call 0x004556D0 (ZTreeGroup_vf111, __thiscall(this, other), RET 4) are mocked. The 0x004556D0 mock rewrites this->0x87 / 0x8B, so the
// post-state shows that the copy happened BEFORE that call, and its scripted result must come back as the function's EAX (full 32 bits).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZROOM_vf111.cpp"

namespace {
uint32_t __fastcall Slot115(void* self, void*, uint32_t a) {                         // AL: 0 / non-zero (any value), bits 8..31 random
    lab::rec(115, self, a);
    const uint32_t r = lab::ret32();
    switch (r & 3u) {
        case 0:  return r & 0xFFFFFF00u;                                              // AL == 0
        case 1:  return (r & 0xFFFFFF00u) | 1u;
        case 2:  return r | 0x80u;                                                    // AL >= 0x80
        default: return (r & 0xFFFFFF00u) | ((r >> 8) & 0xFEu) | 2u;                // AL non-zero, even
    }
}
uint32_t __fastcall Mock4556D0(void* self, void*, uint32_t other) {
    lab::rec(0x004556D0, self, other);
    if (lab::ret32() & 1) { lab::put32(self, 0x87, lab::ret32()); lab::put32(self, 0x8B, lab::ret32()); }
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0044EE20, 64, ZROOM_vf111) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0044EE20;
    lab::MockVT vt;
    vt.set(115, (void*)&Slot115);
    lab::CallMocks cm;
    cm.mock(0x004556D0, (void*)&Mock4556D0);
    cm.sites({0x0044EE56});                                                           // the `call 0x004556d0` inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xC0], other[0xC0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(other, sizeof other);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, other, sizeof other);
        lab::putp(self, 0, vt.slot);                                                  // (the original never uses this's vtable; keep it plausible)
        lab::putp(other, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, other); }, [&] { return h2::impl::ZROOM_vf111(self, nullptr, other); });
    }
}
