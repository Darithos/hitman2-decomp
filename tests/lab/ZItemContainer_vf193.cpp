// Differential test: ZItemContainer_vf193 (0x00479580) against the original code. EAX = the dword at this+0x88 (full 32 bits compared); nothing is written.
#include "lab.h"
#include "../../src/items/ZItemContainer_vf193.cpp"

LAB_TEST(0x00479580, 7, ZItemContainer_vf193) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00479580;
    alignas(16) uint8_t obj[0xA0];
    lab::Scene sc;
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, obj, sizeof obj);
        lab::Both(c, sc, 0, [&] { return original(obj); }, [&] { return h2::impl::ZItemContainer_vf193(obj, nullptr); });
    }
}
