// Differential test: CSelectListDraw_Clear (0x0055B7B0) against the original code: five stores (one byte, four dwords) into a 0x2800-byte mock object, EAX = 0. The object is random-filled so
// every store is visible in the post-state compare; the full EAX is compared (the original zeroes it first and never touches it again).
#include "lab.h"
#include "../../src/engine/CSelectListDraw_Clear.cpp"

LAB_TEST(0x0055B7B0, 33, CSelectListDraw_Clear) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0055B7B0;
    static uint8_t self[0x2800];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::CSelectListDraw_Clear(self, nullptr); });
    }
}
