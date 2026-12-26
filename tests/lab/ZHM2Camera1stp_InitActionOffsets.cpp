// Differential test: ZHM2Camera1stp_InitActionOffsets (0x004EC1F0). Plain thiscall, no calls: 15 dword stores into a random object, EAX = 0. Compared: EAX and the whole object.
#include "lab.h"
#include "../../src/engine/ZHM2Camera1stp_InitActionOffsets.cpp"

LAB_TEST(0x004EC1F0, 117, ZHM2Camera1stp_InitActionOffsets) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004EC1F0;
    alignas(16) uint8_t self[0x200];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZHM2Camera1stp_InitActionOffsets(self, nullptr); });
    }
}
