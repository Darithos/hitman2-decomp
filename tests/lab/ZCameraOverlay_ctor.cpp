// Differential test: ZCameraOverlay_ctor (0x00447E30) against the original code. Lab v2: both direct calls are mocked (tests/lab/callmock.h):
//  * 0x00438A60 (base constructor, thiscall, 3 stack args): logs its arguments and FILLS the whole object with scripted bytes, so a dropped or mis-ordered field store shows in the post-state;
//  * 0x005C2BE0 (matrix initialiser on this+0x44, thiscall, no args): logs `this` and overwrites 0x44 bytes at this+0x44 (covers the stores at +0x68/+0x6C/+0x70/+0x74/+0x78/+0x7C/+0x84 that the
//    original makes BEFORE the call: a version that called it earlier would leave different bytes).
// EAX = this (full 32 bits compared). The four degree -> radian multiplications use the .rdata constant at 0x00640838 (x87, compared bit for bit through the object post-state).
// The MSVC 6 exception frame of the original (fs:[0]) is not reproduced.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZCameraOverlay_ctor.cpp"

namespace {
uint32_t __fastcall M438A60(void* self, void*, uint32_t a1, uint32_t a2, uint32_t a3) {
    lab::rec(0x00438A60, self, a1, a2, a3);
    for (size_t k = 0; k + 4 <= 0x100; k += 4) lab::put32(self, k, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M5C2BE0(void* self, void*) {
    lab::rec(0x005C2BE0, self);
    for (size_t k = 0; k < 0x44; k += 4) lab::put32(self, k, lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00447E30, 346, ZCameraOverlay_ctor) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x00447E30;
    lab::CallMocks cm;
    cm.mock(0x00438A60, (void*)&M438A60);
    cm.mock(0x005C2BE0, (void*)&M5C2BE0);
    cm.sites({0x00447E5E, 0x00447F71});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    alignas(16) uint8_t self[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); }, [&] { return h2::impl::ZCameraOverlay_ctor(self, nullptr, a1, a2, a3); });
    }
}
