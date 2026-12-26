// Differential test: FUN_005c7360 (0x005C7360, __thiscall(ctx), RET 4) against the original code. A cell arena of sixteen 0x20-byte cells (grid base = the arena, stride [grid+0xC] = 0x20); `this` is one of the cells.
// Cell words [+2..+8] are the four child indices (0 or 1..14), [+0xC] the item list head (null or one of three head blocks). ctx = {grid, item, depth, target depth, x, y}: depth / target depth 0..4 apart, x and y random
// 16-bit values (all quadrants). The pool iterator 0x005C1BC0 (thiscall on the grid, 1 arg, RET 4; mocked at 0x005C73CC) writes a scripted index (low word chosen, random high word) through its out pointer and returns the
// cell of that index (the original passes the address of its own argument slot, we pass a local: the pointer is not logged). The pool is exhausted ([grid+0x10] == [grid+8]) in a quarter of the cases.
// cov_waiver: the null-parent stores at 0x005C73E5 / 0x005C73E8 cannot run (EBX was dereferenced just before).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005c7360.cpp"

namespace {
alignas(16) uint8_t T73_arena[16 * 0x20], T73_grid[0x20], T73_ctx[0x20], T73_item[0x20], T73_head[3][0x20];
uint32_t __fastcall T73_Next(void* self, void*, uint32_t* out) {
    lab::rec(0x005C1BC0u, self);
    const uint32_t idx = 1 + lab::ret32() % 14u;
    *out = idx | (lab::ret32() & 0xFFFF0000u);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(T73_arena)) + idx * 0x20u;
}
} // namespace

LAB_TEST(0x005C7360, 295, FUN_005c7360) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005C7360;
    lab::CallMocks cm;
    cm.mock(0x005C1BC0, (void*)&T73_Next);
    cm.sites({0x005C73CC});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.add(T73_arena, sizeof T73_arena);
    sc.add(T73_grid, sizeof T73_grid);
    sc.add(T73_ctx, sizeof T73_ctx);
    sc.add(T73_item, sizeof T73_item);
    for (int k = 0; k < 3; ++k) sc.add(T73_head[k], sizeof T73_head[k]);
    const uint32_t base = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(T73_arena));
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, T73_arena, sizeof T73_arena);
        lab::fill(c.rng, T73_grid, sizeof T73_grid);
        lab::fill(c.rng, T73_ctx, sizeof T73_ctx);
        lab::fill(c.rng, T73_item, sizeof T73_item);
        for (int k = 0; k < 3; ++k) lab::fill(c.rng, T73_head[k], sizeof T73_head[k]);
        for (uint32_t k = 0; k < 16; ++k) {
            uint8_t* const cell = T73_arena + k * 0x20;
            for (uint32_t w = 0; w < 4; ++w) {
                const uint16_t v = c.rng.below(3) == 0 ? 0 : static_cast<uint16_t>(1 + c.rng.below(14));
                std::memcpy(cell + 2 + 2 * w, &v, 2);
            }
            lab::putp(cell, 0xC, c.rng.below(2) ? nullptr : (void*)T73_head[c.rng.below(3)]);
        }
        lab::put32(T73_grid, 0, base);
        lab::put32(T73_grid, 0xC, 0x20);
        const uint32_t lim = c.rng.u32() & 0xFF;
        lab::put32(T73_grid, 8, lim);
        lab::put32(T73_grid, 0x10, c.rng.below(4) == 0 ? lim : lim + 1 + c.rng.below(5));
        lab::putp(T73_ctx, 0, T73_grid);
        lab::putp(T73_ctx, 4, T73_item);
        const uint32_t depth = c.rng.below(5);
        lab::put32(T73_ctx, 8, depth);
        lab::put32(T73_ctx, 0xC, c.rng.below(4) == 0 ? depth : depth + c.rng.below(4));
        lab::put32(T73_ctx, 0x10, c.rng.u32() & 0xFFFF);
        lab::put32(T73_ctx, 0x18, c.rng.u32() & 0xFFFF);
        uint8_t* const self = T73_arena + 0x20 * c.rng.below(15);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, T73_ctx); }, [&] { return h2::impl::FUN_005c7360(self, nullptr, T73_ctx); });
    }
}
