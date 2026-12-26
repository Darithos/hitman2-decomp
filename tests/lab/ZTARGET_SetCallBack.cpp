// Differential test: ZTARGET_SetCallBack (0x0046FC90, __thiscall, four stack arguments, RET 0x10) against the original code. Four dword stores at this+0x3D/+0x41/+0x45/+0x49 (odd
// offsets) from the four arguments in order; EAX = the third argument (a2), compared in full. The block is random-filled first, so a store at the wrong offset or width shows in the post-state.
#include "lab.h"
#include "../../src/engine/ZTARGET_SetCallBack.cpp"

LAB_TEST(0x0046FC90, 33, ZTARGET_SetCallBack) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x0046FC90;
    alignas(16) uint8_t self[0x60];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a0 = c.rng.u32(), a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a0, a1, a2, a3); }, [&] { return h2::impl::ZTARGET_SetCallBack(self, nullptr, a0, a1, a2, a3); });
    }
}
