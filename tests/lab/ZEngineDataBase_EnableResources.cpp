// Differential test: ZEngineDataBase_EnableResources (0x00424680) against the original code.
#include "lab.h"
#include "../../src/engine/ZEngineDataBase_EnableResources.cpp"

LAB_TEST(0x00424680, 18, ZEngineDataBase_EnableResources) {
    typedef uint32_t(__thiscall * Fn)(void*);                        // EAX = the counter after the call (compared in full)
    const Fn original = (Fn)0x00424680;
    alignas(16) static uint8_t eng[0x5D40];
    lab::Scene sc;
    sc.add(eng, sizeof eng);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, eng, sizeof eng);
        switch (c.rng.below(4)) {
            case 0: lab::put32(eng, 0x5D23, 0); break;
            case 1: lab::put32(eng, 0x5D23, 1); break;
            case 2: lab::put32(eng, 0x5D23, 0xFFFFFFFFu); break;
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(eng); }, [&] { return h2::impl::ZEngineDataBase_EnableResources(eng, nullptr); });
    }
}
