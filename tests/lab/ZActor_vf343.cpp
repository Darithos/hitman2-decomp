// Differential test: ZActor_vf343 (0x00469A60) against the original code.
#include "lab.h"
#include "../../src/player/ZActor_vf343.cpp"

LAB_TEST(0x00469A60, 16, ZActor_vf343) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);                 // EAX = the argument pointer (compared in full; original and ours work on the same blocks)
    const Fn original = (Fn)0x00469A60;
    alignas(16) uint8_t self[0x4BB + 4 * 20 + 0x10], obj[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        void* arg = obj;
        if (c.rng.below(4) == 0) {                                   // the object is a table slot of this: its index is read before the store
            const uint32_t j = c.rng.below(20);
            arg = self + 0x4BB + 4 * j;
            lab::put32(self, 0x4BB + 4 * j, c.rng.below(20));
        } else {
            lab::put32(obj, 0, c.rng.below(20));
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); },
                  [&] { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::impl::ZActor_vf343(self, nullptr, arg))); });
    }
}
