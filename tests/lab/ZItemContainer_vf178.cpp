// Differential test: ZItemContainer_vf178 (0x004793B0) against the original code.
#include "lab.h"
#include "../../src/items/ZItemContainer_vf178.cpp"

LAB_TEST(0x004793B0, 35, ZItemContainer_vf178) {
    typedef bool(__thiscall * Fn)(void*, const void*);
    const Fn original = (Fn)0x004793B0;
    alignas(16) uint8_t self[0x20] = {};
    alignas(16) uint8_t obj[0x20], cls[0x40];
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, obj, sizeof obj);
        lab::fill(c.rng, cls, sizeof cls);
        lab::putp(obj, 0xC, cls);
        switch (c.rng.below(3)) {
            case 0: lab::put32(cls, 0x23, 0x1007D9); break;                          // the matching id
            case 1: lab::put32(cls, 0x23, 0x1007D9 + 1 + c.rng.below(8)); break;     // a neighbouring id
            default: break;                                                            // random bytes
        }
        const void* arg = c.rng.below(8) == 0 ? nullptr : obj;
        const bool o = lab::Orig(c, [&] { return original(self, arg); });
        const bool m = h2::impl::ZItemContainer_vf178(self, nullptr, arg);
        c.eq32(o, m, "return");
    }
}
