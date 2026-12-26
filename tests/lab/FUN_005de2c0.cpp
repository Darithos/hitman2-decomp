// Differential test: FUN_005de2c0 (0x005DE2C0) against the original code: tree rotation of node x (ECX) about its RIGHT child, EDX = the address of the cell holding the root pointer; TRUE REGISTER
// CONVENTION, no stack argument, plain RET; EAX = the pivot y (full EAX compared). Twelve nodes with fully random link fields (parent always non-null, children null one time in three, x's right child
// always non-null; links may alias x, y, the parent, the grandchild) in one arena + the root cell block: the root cell holds x (root path) or a random node; mode 2 makes x the left child of its parent
// (`x == [parent+5]` path), the others the right child path. The lab compares every node and the root cell afterwards (all the stores of the original, in value).
#include "lab.h"
#include "../../src/engine/FUN_005de2c0.cpp"

namespace {
constexpr int kNN = 12;
constexpr uint32_t kNS = 0x20;
alignas(16) uint8_t g_arena[kNN * kNS];
alignas(16) uint8_t g_cell[16];
uint32_t PtrOf(int i) { return (uint32_t)(uintptr_t)(g_arena + i * kNS); }
}

LAB_TEST(0x005DE2C0, 70, FUN_005de2c0) {
    typedef uint32_t(__fastcall * Fn)(void*, void*);
    const Fn original = (Fn)0x005DE2C0;
    lab::Scene sc;
    sc.add(g_arena, sizeof g_arena);
    sc.add(g_cell, sizeof g_cell);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, g_arena, sizeof g_arena);
        lab::fill(c.rng, g_cell, sizeof g_cell);
        for (int n = 0; n < kNN; ++n) {
            lab::put32(g_arena + n * kNS, 1, PtrOf((int)c.rng.below(kNN)));
            lab::put32(g_arena + n * kNS, 5, c.rng.below(3) == 0 ? 0u : PtrOf((int)c.rng.below(kNN)));
            lab::put32(g_arena + n * kNS, 9, c.rng.below(3) == 0 ? 0u : PtrOf((int)c.rng.below(kNN)));
        }
        const int xi = (int)c.rng.below(kNN);
        uint8_t* const x = g_arena + xi * kNS;
        lab::put32(x, 9, PtrOf((int)c.rng.below(kNN)));                          // the pivot child is never null
        const int mode = (int)c.rng.below(4);
        lab::put32(g_cell, 0, mode == 0 ? PtrOf(xi) : PtrOf((int)c.rng.below(kNN)));
        if (mode == 2) {                                                          // x is the left child of its parent
            uint8_t* const p = (uint8_t*)(uintptr_t)lab::get32(x, 1);
            lab::put32(p, 5, PtrOf(xi));
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(x, g_cell); }, [&] { return (uint32_t)(uintptr_t)h2::impl::FUN_005de2c0(x, g_cell); });
    }
}
