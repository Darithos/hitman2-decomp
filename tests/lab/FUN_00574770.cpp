// Differential test: FUN_00574770 (0x00574770): copy three dwords from *src to *this, return this (thiscall + 1 stack argument, RET 4). One 0x40-byte arena holds both objects at random
// 4-byte offsets, so overlapping source and destination (same address, +-4, +-8) are driven too; EAX (= this) and the whole arena are compared.
#include "lab.h"
#include "../../src/engine/FUN_00574770.cpp"

LAB_TEST(0x00574770, 25, FUN_00574770) {
    typedef void*(__thiscall * Fn)(void*, const void*);
    const Fn original = (Fn)0x00574770;
    alignas(16) uint8_t arena[0x40];
    lab::Scene sc;
    sc.add(arena, sizeof arena);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, arena, sizeof arena);
        uint8_t* dst = arena + 4 * c.rng.below(8);
        uint8_t* src = arena + 4 * c.rng.below(8);
        if ((i & 3) == 0) src = dst;
        if ((i & 3) == 1) src = dst + 4;
        if ((i & 3) == 2 && dst >= arena + 4) src = dst - 4;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(dst, src); }, [&] { return h2::impl::FUN_00574770(dst, nullptr, src); });
    }
}
