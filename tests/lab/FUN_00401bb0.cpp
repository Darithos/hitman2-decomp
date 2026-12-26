// Differential test: FUN_00401bb0 (0x00401BB0) against the original code: __thiscall, ECX is an input VALUE (stored, not dereferenced), two stack arguments (RET 8): out[0] = ECX; out[1] = b; return out.
// The output pair sits inside a larger random block (neighbouring bytes must not change); the full EAX (= the first stack argument) is compared. Run through the Scene so the post-state is compared.
#include "lab.h"
#include "../../src/engine/FUN_00401bb0.cpp"

LAB_TEST(0x00401BB0, 16, FUN_00401bb0) {
    typedef void*(__thiscall * Fn)(uint32_t, void*, uint32_t);
    const Fn original = (Fn)0x00401BB0;
    alignas(16) uint8_t blk[0x40];
    lab::Scene sc;
    sc.add(blk, sizeof blk);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, blk, sizeof blk);
        void* const out = blk + 8 + (c.rng.u32() & 0x10);
        const uint32_t ecxv = c.rng.u32(), b = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return reinterpret_cast<uint32_t>(original(ecxv, out, b)); },
                  [&] { return reinterpret_cast<uint32_t>(h2::impl::FUN_00401bb0(ecxv, nullptr, out, b)); });
    }
}
