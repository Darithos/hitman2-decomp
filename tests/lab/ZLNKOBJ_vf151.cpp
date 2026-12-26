// Differential test: ZLNKOBJ_vf151 (0x0047BD90) against the original code, with a mock vtable that logs the zero-initialised buffer.
#include "lab.h"
#include "../../src/engine/ZLNKOBJ_vf151.cpp"

namespace {
// slot 150: the buffer lives on the caller's stack, so its three dwords (which must be zero) are logged by value
// it returns a scripted value in EAX: ZLNKOBJ_vf151 hands it back to its caller
uint32_t __fastcall Slot150(void* self, void*, uint32_t a, uint32_t b, uint32_t c, uint32_t* buf) {
    lab::rec(150, self, a, b, c, buf[0], buf[1], buf[2]);
    buf[0] = lab::ret32();
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0047BD90, 61, ZLNKOBJ_vf151) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);   // EAX = the result of the vf150 call
    const Fn original = (Fn)0x0047BD90;
    lab::MockVT vt;
    vt.set(150, (void*)&Slot150);
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        const uint32_t a = c.rng.u32(), b = c.rng.u32(), cc = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b, cc); }, [&] { return h2::impl::ZLNKOBJ_vf151(self, nullptr, a, b, cc); });
    }
}
