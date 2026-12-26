// Differential test: CClothBundle_GetHitmanAs (0x004CC730, `mov eax,[ecx+0x74] ; ret`, __thiscall getter) against the original code: full EAX compared, the object must be unchanged.
#include "lab.h"
#include "../../src/engine/CClothBundle_GetHitmanAs.cpp"

LAB_TEST(0x004CC730, 4, CClothBundle_GetHitmanAs) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004CC730;
    alignas(16) uint8_t self[0x90];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::CClothBundle_GetHitmanAs(self, nullptr); });
    }
}
