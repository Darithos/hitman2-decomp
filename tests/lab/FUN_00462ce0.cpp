// Differential test: FUN_00462ce0 (0x00462CE0, __thiscall, no argument, plain RET) against the original code: zeroes three dwords and returns EAX = 0 (`xor eax,eax`, all of EAX: compared in
// full). The block around the vector is random so a store at the wrong offset or of the wrong width shows in the post-state.
#include "lab.h"
#include "../../src/engine/FUN_00462ce0.cpp"

LAB_TEST(0x00462CE0, 11, FUN_00462ce0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00462CE0;
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00462ce0(self, nullptr); });
    }
}
