// Differential test: FUN_005e1fb0 (0x005E1FB0, __thiscall, no stack argument, plain RET) against the original code: record at this+0x18 = {container*, index, limit}: [p+4] = 0 first, then
// [p+8] = [container+8]. The container pointer is driven to a separate block and to ALIASING positions inside `this` (so that the container's dword 8 is the record's own +4 / +8 / +0 field,
// where the order "store 0, then read" matters). EAX = this + 0x18 in full.
#include "lab.h"
#include "../../src/engine/FUN_005e1fb0.cpp"

LAB_TEST(0x005E1FB0, 19, FUN_005e1fb0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005E1FB0;
    alignas(16) uint8_t self[0x60];
    alignas(16) uint8_t other[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(other, sizeof other);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, other, sizeof other);
        const uint32_t pick = c.rng.below(8);
        uint8_t* q;
        switch (pick) {
            case 0: q = self + 0x18; break;          // [q+8] = [p+8]
            case 1: q = self + 0x14; break;          // [q+8] = [p+4]  (just zeroed)
            case 2: q = self + 0x10; break;          // [q+8] = [p+0]  (the pointer itself)
            case 3: q = self + 0x20; break;
            case 4: q = self + 0x0C; break;
            default: q = other; break;
        }
        lab::putp(self, 0x18, q);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return (uint32_t)(uintptr_t)h2::impl::FUN_005e1fb0(self, nullptr); });
    }
}
