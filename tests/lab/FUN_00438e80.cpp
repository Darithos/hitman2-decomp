// Differential test: FUN_00438e80 (0x00438E80), __stdcall(dst, b, c, d), RET 0x10, no calls, no globals. The four pointers are placed at random (also overlapping, also identical) dword offsets inside ONE arena
// block, so the read-then-write order of the nine dword copies is checked (a source that overlaps the destination). EAX = dst, compared in full.
#include "lab.h"
#include "../../src/engine/FUN_00438e80.cpp"

LAB_TEST(0x00438E80, 69, FUN_00438e80) {
    typedef uint32_t(__stdcall * Fn)(void*, const void*, const void*, const void*);
    const Fn original = (Fn)0x00438E80;
    alignas(16) uint8_t arena[0x100];
    lab::Scene sc;
    sc.add(arena, sizeof arena);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, arena, sizeof arena);
        const bool wide = (i & 1) != 0;                              // wide: no overlap guaranteed; narrow: heavy overlap
        const uint32_t span = wide ? 0x60 : 0x14;
        void* const dst = arena + 4 * c.rng.below(span / 4 + 1);
        const void* const b = arena + 4 * c.rng.below(span / 4 + 1);
        const void* const cc = arena + 4 * c.rng.below(span / 4 + 1);
        const void* const dd = (c.rng.below(5) == 0) ? static_cast<const void*>(dst) : static_cast<const void*>(arena + 4 * c.rng.below(span / 4 + 1));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(dst, b, cc, dd); }, [&] { return h2::impl::FUN_00438e80(nullptr, nullptr, dst, b, cc, dd); });
    }
}
