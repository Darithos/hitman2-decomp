// Differential test: FUN_005b8e40 (0x005B8E40, __thiscall, newOwner + position, RET 8) against the original code. No calls, no globals. The original returns leftover EAX values (found node,
// tail, old next node, old owner, or the caller's EAX when the node had no owner), so it is run through lab::EaxThunk with a random entry EAX and ours gets it as `entryEax`; EAX compared in full.
// Mock lists: two owner blocks (head [0x24], tail [0x28]) and eight node blocks (owner [0x2C], next [0x30], prev [0x34]); the moved node (`self`) is unowned (no unlink) or a member of owner
// A's consistent doubly linked list at the head / middle / tail / alone. The new owner is null, A (same owner) or B; positions: -1, 0, 1.. past the end, and -2 (walks to the end).
// All nodes, owners and the object are compared after the call.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005b8e40.cpp"

LAB_TEST(0x005B8E40, 186, FUN_005b8e40) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, int32_t);
    lab::EaxThunk th(0x005B8E40);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t own[2][0x40];
    alignas(16) uint8_t nd[8][0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(own[0], 0x40);
    sc.add(own[1], 0x40);
    for (int n = 0; n < 8; ++n) sc.add(nd[n], 0x40);
    auto build = [&](uint8_t* owner, std::vector<uint8_t*> nodes) {
        lab::put32(owner, 0x24, nodes.empty() ? 0u : (uint32_t)(uintptr_t)nodes.front());
        lab::put32(owner, 0x28, nodes.empty() ? 0u : (uint32_t)(uintptr_t)nodes.back());
        for (size_t k = 0; k < nodes.size(); ++k) {
            lab::putp(nodes[k], 0x2C, owner);
            lab::put32(nodes[k], 0x30, k + 1 < nodes.size() ? (uint32_t)(uintptr_t)nodes[k + 1] : 0u);
            lab::put32(nodes[k], 0x34, k > 0 ? (uint32_t)(uintptr_t)nodes[k - 1] : 0u);
        }
    };
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, own[0], 0x40);
        lab::fill(c.rng, own[1], 0x40);
        for (int n = 0; n < 8; ++n) lab::fill(c.rng, nd[n], 0x40);
        const uint32_t k = c.rng.u32();
        th.set(k);
        // owner A's list: `self` somewhere among 0..3 other nodes, or `self` unowned
        const uint32_t mode = c.rng.below(6);
        std::vector<uint8_t*> la, lb;
        const uint32_t na = c.rng.below(4), nb = c.rng.below(4);
        for (uint32_t q = 0; q < na; ++q) la.push_back(nd[q]);
        for (uint32_t q = 0; q < nb; ++q) lb.push_back(nd[4 + q]);
        if (mode == 0) {
            lab::put32(self, 0x2C, 0);                                         // no owner
        } else {
            la.insert(la.begin() + c.rng.below((uint32_t)la.size() + 1), self);
        }
        build(own[0], la);
        build(own[1], lb);
        if (mode == 0 && c.rng.coin()) { lab::put32(own[0], 0x24, 0); lab::put32(own[0], 0x28, 0); }
        uint32_t newOwner;
        switch (c.rng.below(5)) {
            case 0: newOwner = 0; break;
            case 1: newOwner = (uint32_t)(uintptr_t)own[0]; break;
            default: newOwner = (uint32_t)(uintptr_t)own[1]; break;
        }
        int32_t pos;
        switch (c.rng.below(7)) {
            case 0: pos = -1; break;
            case 1: pos = -2; break;
            case 2: pos = 0; break;
            default: pos = (int32_t)c.rng.below(6); break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, newOwner, pos); }, [&] { return h2::impl::FUN_005b8e40(self, k, newOwner, pos); });
    }
}
