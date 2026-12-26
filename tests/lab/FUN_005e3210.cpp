// Differential test: FUN_005e3210 (0x005E3210, __thiscall (this, pa, pb), RET 8): *(uint32_t*)this = *pa; *(uint8_t*)(this+4) = *pb (read AFTER the dword store); EAX = this. pa / pb sometimes alias
// `this` (pb == this+0..4: the byte read sees the new dword; pa == this: self copy). EAX and every block are compared.
#include "lab.h"
#include "../../src/engine/FUN_005e3210.cpp"

LAB_TEST(0x005E3210, 22, FUN_005e3210) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*, const void*);
    const Fn original = (Fn)0x005E3210;
    alignas(16) uint8_t self[0x20], src[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(src, sizeof src);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, src, sizeof src);
        const void* pa = src + 1;
        const void* pb = src + 9;
        switch (c.rng.below(8)) {
            case 0: pb = self; break;
            case 1: pb = self + 1; break;
            case 2: pb = self + 2; break;
            case 3: pb = self + 3; break;
            case 4: pb = self + 4; break;
            case 5: pa = self; break;
            case 6: pa = self + 2; pb = self + 5; break;
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, pa, pb); }, [&] { return (uint32_t)(uintptr_t)h2::impl::FUN_005e3210(self, nullptr, pa, pb); });
    }
}
