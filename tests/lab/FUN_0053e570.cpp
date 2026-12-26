// Differential test: FUN_0053e570 (0x0053E570, __thiscall(this, v), RET 4) against the original code.
// self and the arena are 0x200-byte blocks aligned to 0x100. The 16 pointers at self+0x7E + 0x18*i + {0, 4, 8, 0xC} point into the arena (offset 0..0x60) or,
// in alias iterations (every other one, 1 in 4 pointers), back into self at F - 0x95 for a pointer field F >= 0x95, so that a +0x95 byte store replaces the LOW
// byte of that pointer field (before or after it is read, by order): the store / load order is visible in the post-state. A pointer changed that way lands at
// block + low byte; in alias iterations the low byte of v is 0x51..0xFF so the second-order store (+0x95) stays inside the block and past the pointer fields.
// v: a random dword (only its low byte is used). The full EAX (this + 0xE6) is compared.
#include "lab.h"
#include "../../src/engine/FUN_0053e570.cpp"

namespace {
alignas(256) uint8_t k3e570_self[0x200];
alignas(256) uint8_t k3e570_arena[0x200];
} // namespace

LAB_TEST(0x0053E570, 61, FUN_0053e570) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0053E570;
    lab::Scene sc;
    sc.add(k3e570_self, sizeof k3e570_self);
    sc.add(k3e570_arena, sizeof k3e570_arena);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, k3e570_self, sizeof k3e570_self);
        lab::fill(c.rng, k3e570_arena, sizeof k3e570_arena);
        const bool alias = (i & 1) != 0;
        for (uint32_t g = 0; g < 4; ++g)
            for (uint32_t k = 0; k < 4; ++k) {
                const size_t off = 0x7E + 0x18 * g + 4 * k;
                if (alias && c.rng.below(4) == 0) {
                    size_t f;
                    do { f = 0x7E + 0x18 * c.rng.below(4) + 4 * c.rng.below(4); } while (f < 0x95);
                    lab::putp(k3e570_self, off, k3e570_self + (f - 0x95));
                } else {
                    lab::putp(k3e570_self, off, k3e570_arena + c.rng.below(0x61));
                }
            }
        uint32_t v = c.rng.u32();
        if (alias) v = (v & 0xFFFFFF00u) | (0x51u + c.rng.below(0xAF));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(k3e570_self, v); },
                  [&] { return h2::impl::FUN_0053e570(k3e570_self, nullptr, v); });
    }
}
