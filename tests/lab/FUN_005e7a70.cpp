// Differential test: FUN_005e7a70 (0x005E7A70, __thiscall, one pointer argument, RET 4) against the original code: this.{+4,+8,+0} = src.{+4,+8,+0}, EAX = [src]. The load/store ORDER matters
// when src overlaps this: both live in ONE arena block and the offset of src against this is drawn from -12..+12 (0 = the same record, +-4 / +-8 shifted overlaps) as well as a disjoint record.
#include "lab.h"
#include "../../src/engine/FUN_005e7a70.cpp"

LAB_TEST(0x005E7A70, 23, FUN_005e7a70) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*);
    const Fn original = (Fn)0x005E7A70;
    alignas(16) uint8_t arena[0x60];
    lab::Scene sc;
    sc.add(arena, sizeof arena);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, arena, sizeof arena);
        uint8_t* self = arena + 0x20;
        uint8_t* src = (c.rng.below(4) == 0) ? arena + 0x40 : self + ((int)c.rng.below(25) - 12);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, src); }, [&] { return h2::impl::FUN_005e7a70(self, nullptr, src); });
    }
}
