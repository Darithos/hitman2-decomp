// Differential test: FUN_005b9f80 (0x005B9F80, __thiscall(blk, n), RET 8) against the original code. `this` is one 0xA140-byte block holding the two pool sub-objects (vtable pointers at +0x1CC / +0x1EA; mock slot 2 of
// the first (finds the owner, 2 args) and slot 0 of both (1 arg)), the free stack of recycled owners ([+0x1C4], array +0x34), the two recycle stacks ([+0xA12C] / array +0x952C and [+0x5624] / array +0x4624) and the
// counters the tail touches ([+0], [+0x1E9], [+0x218]). The heap block `blk` has a random size [blk+8] so that the rest (diff) is below, at and above the 0x18 threshold. Cases: owner found by the mock / not found with
// a recycled owner on the stack / not found with an empty stack (second pool call) / the owner's first pointer null or set.
#include "lab.h"
#include "../../src/engine/FUN_005b9f80.cpp"

namespace {
alignas(16) uint8_t T9f_this[0xA140], T9f_blk[0x200], T9f_own[0x40], T9f_nxt[0x40], T9f_node[0x40];
uint32_t T9f_found = 0;
uint32_t __fastcall T9f_A2(void* self, void*, uint32_t a, uint32_t b) { lab::rec(0x1002u, self, a, b); return T9f_found ? static_cast<uint32_t>(reinterpret_cast<uintptr_t>(T9f_own)) : 0u; }
uint32_t __fastcall T9f_A0(void* self, void*, uint32_t a) { lab::rec(0x1000u, self, a); return lab::ret32(); }
uint32_t __fastcall T9f_B0(void* self, void*, uint32_t a) { lab::rec(0x2000u, self, a); return lab::ret32(); }
} // namespace

LAB_TEST(0x005B9F80, 268, FUN_005b9f80) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t);
    const Fn original = (Fn)0x005B9F80;
    static lab::MockVT avt, bvt;
    avt.set(2, (void*)&T9f_A2);
    avt.set(0, (void*)&T9f_A0);
    bvt.set(0, (void*)&T9f_B0);
    lab::Scene sc;
    sc.add(T9f_this, sizeof T9f_this);
    sc.add(T9f_blk, sizeof T9f_blk);
    sc.add(T9f_own, sizeof T9f_own);
    sc.add(T9f_nxt, sizeof T9f_nxt);
    sc.add(T9f_node, sizeof T9f_node);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, T9f_this, 0x600);
        std::memset(T9f_this + 0x600, 0, sizeof T9f_this - 0x600);
        lab::fill(c.rng, T9f_blk, sizeof T9f_blk);
        lab::fill(c.rng, T9f_own, sizeof T9f_own);
        lab::fill(c.rng, T9f_nxt, sizeof T9f_nxt);
        lab::fill(c.rng, T9f_node, sizeof T9f_node);
        lab::putp(T9f_this, 0x1CC, avt.slot);
        lab::putp(T9f_this, 0x1EA, bvt.slot);
        lab::put32(T9f_this, 0x1C4, c.rng.below(2) ? 0u : 1 + c.rng.below(4));
        lab::put32(T9f_this, 0xA12C, c.rng.below(5));
        lab::put32(T9f_this, 0x5624, c.rng.below(5));
        for (uint32_t k = 0; k < 6; ++k) {
            lab::putp(T9f_this, 0x34 + k * 4, T9f_own);
            lab::putp(T9f_this, 0x952C + k * 4, T9f_own);
            lab::putp(T9f_this, 0x4624 + k * 4, T9f_node);
        }
        lab::put32(T9f_own, 0x11, c.rng.below(2) ? 0u : static_cast<uint32_t>(reinterpret_cast<uintptr_t>(T9f_nxt)));
        const uint32_t n = c.rng.below(0x30);
        uint32_t diff;
        switch (c.rng.below(5)) {
        case 0: diff = 0x18; break;
        case 1: diff = 0x19; break;
        case 2: diff = c.rng.below(0x19); break;
        default: diff = 0x19 + c.rng.below(0x40); break;
        }
        lab::put32(T9f_blk, 8, n + diff);
        T9f_found = c.rng.below(3) == 0;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(T9f_this, T9f_blk, n); }, [&] { return h2::impl::FUN_005b9f80(T9f_this, nullptr, T9f_blk, n); });
    }
}
