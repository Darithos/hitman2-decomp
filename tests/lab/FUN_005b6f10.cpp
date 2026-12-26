// Differential test: FUN_005b6f10 (0x005B6F10, `mov eax,[esp+4] ; mov eax,[eax] ; ret 4`) against the original code. One stack argument (RET 4), ECX unread
// (a random ECX is passed to both); the argument points at a random place in a filled block; the full EAX is compared.
#include "lab.h"
#include "../../src/engine/FUN_005b6f10.cpp"

LAB_TEST(0x005B6F10, 9, FUN_005b6f10) {
    typedef uint32_t(__fastcall * Fn)(uint32_t, uint32_t, void*);   // ECX / EDX junk, one stack argument popped by RET 4
    const Fn original = (Fn)0x005B6F10;
    alignas(16) uint8_t blk[0x40];
    lab::Scene sc;
    sc.add(blk, sizeof blk);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, blk, sizeof blk);
        void* const p = blk + 4 * c.rng.below(12);
        const uint32_t e1 = c.rng.u32(), e2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(e1, e2, p); }, [&] { return h2::impl::FUN_005b6f10(nullptr, nullptr, p); });
    }
}
