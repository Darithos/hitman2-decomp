// Differential test: ZHM2CameraClass_vf160 (0x004ED650) against the original code. The function returns the dword global 0x0068C098 (declared, randomised per case).
#include "lab.h"
#include "../../src/engine/ZHM2CameraClass_vf160.cpp"

LAB_TEST(0x004ED650, 6, ZHM2CameraClass_vf160) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004ED650;
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.global(0x0068C098, 4);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sc.randomizeGlobals(c.rng);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZHM2CameraClass_vf160(self, nullptr); });
    }
}
