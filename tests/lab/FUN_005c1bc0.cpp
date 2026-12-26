// Differential test: FUN_005c1bc0 (0x005C1BC0, pool iterator "next with index") against the original code. __thiscall, one stack argument (RET 4); EAX = 0 at the end (and *out = 0xFFFFFFFF) or
// stride * (u16)table[pos] + base with *out = the index and [+0x10] incremented, compared in full. The output pointer is a separate block, or aliases the object (this+0, +4, +0xC, +0x10) so the read-after-store
// order (the original re-reads [ecx+0x10], [ecx+0xC], [edx] and [ecx] after the store) is observable.
#include "lab.h"
#include "../../src/engine/FUN_005c1bc0.cpp"

LAB_TEST(0x005C1BC0, 50, FUN_005c1bc0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005C1BC0;
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t table[0x80];
    alignas(16) uint8_t out[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(table, sizeof table);
    sc.add(out, sizeof out);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, table, sizeof table);
        lab::fill(c.rng, out, sizeof out);
        lab::putp(self, 0x04, table);
        const uint32_t pos = c.rng.below(0x40);
        lab::put32(self, 0x10, pos);
        if (c.rng.below(3) == 0) lab::put32(self, 0x08, pos);
        void* o = out;
        switch (c.rng.below(10)) {
            case 0: o = self + 0x0; break;
            case 1: o = self + 0x4; break;
            case 2: o = self + 0xC; break;
            case 3: o = self + 0x10; break;
            case 4: o = self + 0x8; break;
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, o); }, [&] { return h2::impl::FUN_005c1bc0(self, nullptr, o); });
    }
}
