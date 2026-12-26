// Differential test: FUN_005e6e40 (0x005E6E40) against the original code (__thiscall, no argument, plain RET): EAX = the dword that the pointer [this] points to. Full EAX compared.
#include "lab.h"
#include "../../src/engine/FUN_005e6e40.cpp"

LAB_TEST(0x005E6E40, 5, FUN_005e6e40) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005E6E40;
    alignas(16) uint8_t self[0x20], data[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(data, sizeof data);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, data, sizeof data);
        lab::putp(self, 0, data);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005e6e40(self, nullptr); });
    }
}
