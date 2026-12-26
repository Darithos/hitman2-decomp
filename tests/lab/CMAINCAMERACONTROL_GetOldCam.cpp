// Differential test: CMAINCAMERACONTROL_GetOldCam (0x004C70B0, `mov eax,[ecx+0x9D] ; ret`) against the original code: a random block, EAX (the unaligned dword at +0x9D) compared in full.
#include "lab.h"
#include "../../src/engine/CMAINCAMERACONTROL_GetOldCam.cpp"

LAB_TEST(0x004C70B0, 7, CMAINCAMERACONTROL_GetOldCam) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004C70B0;
    alignas(16) uint8_t self[0xC0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::CMAINCAMERACONTROL_GetOldCam(self, nullptr); });
    }
}
