// Differential test: ZCAMERA_UpdateAlwaysDrawGeoms (0x00430070, __thiscall, one stack argument, RET 4) against the original code. The camera object `self` holds a pointer array at +0x20
// (two inline element slots +0x20 / +0x24) and the count at +0x28 (0..2: 0 = empty list). Per element: 0x005BD0E0 (thiscall, two out pointers, RET 8; site 0x00430094) fills the WHOLE 0x30-byte frame
// from P2 (R2), self's slot 38 (offset 0x98, two stack args, RET 8) logs the frame bytes it is given and rewrites P1's 12 bytes, 0x005BDE10 (thiscall, 5 stack args, RET 0x14; site
// 0x004300C1) logs the element, a1, this, the frame bytes and the zero. The mocks never log stack addresses, they log the CONTENT the pointers show. The slot-38 mock also changes the count in
// some cases (so the re-read of [this+0x28] each iteration is observable). EAX = the last count read, full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZCAMERA_UpdateAlwaysDrawGeoms.cpp"

namespace {
uint8_t* s_cam_self = nullptr;
void __fastcall cam_M0E0(void* self, void*, uint32_t p1, uint32_t p2) {
    lab::rec(0x005BD0E0, self);
    (void)p1;
    for (int k = 0; k < 12; ++k) { const uint32_t v = lab::ret32(); std::memcpy(reinterpret_cast<void*>(static_cast<uintptr_t>(p2) + 4u * k), &v, 4); }
}
uint32_t __fastcall cam_M38(void* self, void*, uint32_t p1, uint32_t p2) {
    uint32_t fr[6];
    std::memcpy(fr, reinterpret_cast<void*>(static_cast<uintptr_t>(p2)), sizeof fr);
    lab::rec(38, self, p1 - p2, fr[0], fr[1], fr[2], fr[3], fr[4], fr[5]);          // P1 - P2 = 12: the pointer layout, not an address
    for (int k = 0; k < 3; ++k) { const uint32_t v = lab::ret32(); std::memcpy(reinterpret_cast<void*>(static_cast<uintptr_t>(p1) + 4u * k), &v, 4); }
    const uint32_t r = lab::ret32();
    if (r % 7 == 0) { const uint32_t n = 2; std::memcpy(s_cam_self + 0x28, &n, 4); }                // the count may GROW to 2 under the loop
    return r;
}
uint32_t __fastcall cam_M1DE10(void* self, void*, uint32_t a1, uint32_t th, uint32_t p1, uint32_t p2, uint32_t z) {
    uint32_t fr[6];
    std::memcpy(fr, reinterpret_cast<void*>(static_cast<uintptr_t>(p2)), sizeof fr);
    lab::rec(0x005BDE10, self, a1, th, p1 - p2, fr[0], fr[1], fr[2], fr[3], fr[4], fr[5], z);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00430070, 107, ZCAMERA_UpdateAlwaysDrawGeoms) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00430070;
    lab::CallMocks cm;
    cm.mock(0x005BD0E0, (void*)&cam_M0E0);
    cm.mock(0x005BDE10, (void*)&cam_M1DE10);
    cm.sites({0x00430094, 0x004300C1});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t els[2][0x20];
    s_cam_self = self;
    lab::MockVT vt;
    vt.set(38, (void*)&cam_M38);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(els, sizeof els);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, els, sizeof els);
        lab::putp(self, 0, vt.slot);
        for (int k = 0; k < 2; ++k) lab::putp(self, 0x20 + 4 * k, els[k]);        // the pointer array is INLINE: two slots at +0x20 / +0x24, the count at +0x28
        const uint32_t cnt = c.rng.below(3);
        lab::put32(self, 0x28, cnt);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::ZCAMERA_UpdateAlwaysDrawGeoms(self, nullptr, a1); });
    }
}
