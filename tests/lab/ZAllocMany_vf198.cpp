// Differential test: ZAllocMany_vf198 (0x0040EAA0) against the original code. `xor eax,eax ; ret 8`: full EAX must be 0 and the object untouched. The original is called
// as a __thiscall with TWO stack arguments and ESP is checked after the calls: a wrong pop count would show up.
#include "lab.h"
#include "../../src/engine/ZAllocMany_vf198.cpp"

namespace {
__declspec(naked) uint32_t espNow() {
    __asm {
        lea eax, [esp + 4]
        ret
    }
}   // the caller's ESP after this call returns
} // namespace

LAB_TEST(0x0040EAA0, 5, ZAllocMany_vf198) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0040EAA0;
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t x = c.rng.u32(), y = c.rng.u32();
        const uint32_t e0 = espNow();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, x, y); }, [&] { return h2::impl::ZAllocMany_vf198(self, nullptr, x, y); });
        c.eq32(e0, espNow(), "esp balance");
    }
}
