// Differential test: FUN_00565df0 (0x00565DF0): [this+4] += 1, EAX = this. The dword is driven to 0 / 0xFFFFFFFF (wrap) as well as random values.
#include "lab.h"
#include "../../src/engine/FUN_00565df0.cpp"

LAB_TEST(0x00565DF0, 6, FUN_00565df0) {
    typedef void*(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00565DF0;
    alignas(16) uint8_t obj[2][0x20];
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        void* const self = obj[c.rng.u32() & 1];
        if ((i & 7) == 0) *reinterpret_cast<uint32_t*>((uint8_t*)self + 4) = 0xFFFFFFFFu;
        if ((i & 7) == 1) *reinterpret_cast<uint32_t*>((uint8_t*)self + 4) = 0u;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00565df0(self, nullptr); });
    }
}
