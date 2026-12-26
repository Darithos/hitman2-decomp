// Differential test: FUN_005eaed0 (0x005EAED0, __thiscall, no argument, plain RET) against the original code: `mov eax,0x6CB068 ; ret` -> EAX = the ADDRESS of the global 0x006CB068 in full
// (address-of: the global is not read, nothing to declare).
#include "lab.h"
#include "../../src/engine/FUN_005eaed0.cpp"

LAB_TEST(0x005EAED0, 6, FUN_005eaed0) {
    typedef void*(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005EAED0;
    alignas(16) uint8_t self[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005eaed0(self, nullptr); });
    }
}
