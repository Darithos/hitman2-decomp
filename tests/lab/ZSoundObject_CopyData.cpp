// Differential test: ZSoundObject_CopyData (0x00454300) against the original code. __thiscall, one stack argument (src), RET 4; no calls, no globals. 24 dwords are copied field by field from src
// into this; the dword at +0x64 is skipped when this == src (the `lea` compare), which is driven (src == this) as well as a partially overlapping src (src = this + 4 / this - 4, where the
// load-then-store order of the original matters). EAX = the last load, [src+0x34], compared in full; the post-state compares both blocks byte for byte.
#include "lab.h"
#include "../../src/engine/ZSoundObject_CopyData.cpp"

LAB_TEST(0x00454300, 143, ZSoundObject_CopyData) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*);
    const Fn original = (Fn)0x00454300;
    alignas(16) uint8_t arena[0x300];
    lab::Scene sc;
    sc.add(arena, sizeof arena);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, arena, sizeof arena);
        uint8_t* self = arena + 0x20;
        uint8_t* src = arena + 0x180;
        switch (c.rng.below(5)) {
            case 0: src = self; break;                // same object: the +0x64 copy is skipped
            case 1: src = self + 4; break;            // overlapping, src above
            case 2: src = self - 4; break;            // overlapping, src below
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, src); }, [&] { return h2::impl::ZSoundObject_CopyData(self, nullptr, src); });
    }
}
