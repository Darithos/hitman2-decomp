// Differential test: CIngameMap_Load2 (0x0053FDB0) against the original code: two dwords (+0x266, +0x26A) are cleared and EAX = 0. The object is random bytes with
// 0x280 bytes of room; the post-state compare shows a wrong offset, width or value. EAX is compared in full (it must be exactly 0).
#include "lab.h"
#include "../../src/game/CIngameMap_Load2.cpp"

LAB_TEST(0x0053FDB0, 15, CIngameMap_Load2) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0053FDB0;
    alignas(16) uint8_t self[0x280];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::CIngameMap_Load2(self, nullptr); });
    }
}
