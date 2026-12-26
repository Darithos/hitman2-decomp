// Differential test: FUN_005ba090 (0x005BA090, __thiscall(blk, n), RET 8) against the original code. Same fixture as FUN_005b9f80's test: `this` is one 0xA140-byte block holding the two pool sub-objects
// (vtable pointers at +0x1CC / +0x1EA; mock slot 2 of the first (finds the owner, 2 args) and slot 0 of both (1 arg)), the free stack of recycled owners ([+0x1C4], array +0x34), the two recycle stacks
// ([+0xA12C] / +0x952C and [+0x5624] / +0x4624) and the counters of the tail ([+0], [+0x1E9], [+0x218]). The heap block has a random size [blk+8] so that diff = size - n is below, at and above 0x18. The
// block is carved from its END here, the result (EAX) is the cut-off block or blk itself. Cases: owner found by the mock / not found with a recycled owner / not found with an empty stack / next pointer null or set.
#include "lab.h"
#include "../../src/engine/FUN_005ba090.cpp"

namespace {
alignas(16) uint8_t Tba_this[0xA140], Tba_blk[0x200], Tba_own[0x40], Tba_nxt[0x40], Tba_node[0x40];
uint32_t Tba_found = 0;
uint32_t __fastcall Tba_A2(void* self, void*, uint32_t a, uint32_t b) { lab::rec(0x1002u, self, a, b); return Tba_found ? static_cast<uint32_t>(reinterpret_cast<uintptr_t>(Tba_own)) : 0u; }
uint32_t __fastcall Tba_A0(void* self, void*, uint32_t a) { lab::rec(0x1000u, self, a); return lab::ret32(); }
uint32_t __fastcall Tba_B0(void* self, void*, uint32_t a) { lab::rec(0x2000u, self, a); return lab::ret32(); }
} // namespace

LAB_TEST(0x005BA090, 274, FUN_005ba090) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t);
    const Fn original = (Fn)0x005BA090;
    static lab::MockVT avt, bvt;
    avt.set(2, (void*)&Tba_A2);
    avt.set(0, (void*)&Tba_A0);
    bvt.set(0, (void*)&Tba_B0);
    lab::Scene sc;
    sc.add(Tba_this, sizeof Tba_this);
    sc.add(Tba_blk, sizeof Tba_blk);
    sc.add(Tba_own, sizeof Tba_own);
    sc.add(Tba_nxt, sizeof Tba_nxt);
    sc.add(Tba_node, sizeof Tba_node);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, Tba_this, 0x600);
        std::memset(Tba_this + 0x600, 0, sizeof Tba_this - 0x600);
        lab::fill(c.rng, Tba_blk, sizeof Tba_blk);
        lab::fill(c.rng, Tba_own, sizeof Tba_own);
        lab::fill(c.rng, Tba_nxt, sizeof Tba_nxt);
        lab::fill(c.rng, Tba_node, sizeof Tba_node);
        lab::putp(Tba_this, 0x1CC, avt.slot);
        lab::putp(Tba_this, 0x1EA, bvt.slot);
        lab::put32(Tba_this, 0x1C4, c.rng.below(2) ? 0u : 1 + c.rng.below(4));
        lab::put32(Tba_this, 0xA12C, c.rng.below(5));
        lab::put32(Tba_this, 0x5624, c.rng.below(5));
        for (uint32_t k = 0; k < 6; ++k) {
            lab::putp(Tba_this, 0x34 + k * 4, Tba_own);
            lab::putp(Tba_this, 0x952C + k * 4, Tba_own);
            lab::putp(Tba_this, 0x4624 + k * 4, Tba_node);
        }
        lab::put32(Tba_own, 0x11, c.rng.below(2) ? 0u : static_cast<uint32_t>(reinterpret_cast<uintptr_t>(Tba_nxt)));
        const uint32_t n = c.rng.below(0x30);
        uint32_t diff;
        switch (c.rng.below(5)) {
        case 0: diff = 0x18; break;
        case 1: diff = 0x19; break;
        case 2: diff = c.rng.below(0x19); break;
        default: diff = 0x19 + c.rng.below(0x40); break;
        }
        lab::put32(Tba_blk, 8, n + diff);
        Tba_found = c.rng.below(3) == 0;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(Tba_this, Tba_blk, n); }, [&] { return h2::impl::FUN_005ba090(Tba_this, nullptr, Tba_blk, n); });
    }
}
