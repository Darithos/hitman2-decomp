// Differential test: FUN_005e5a10 (0x005E5A10) against the original code. __thiscall, two stack arguments (key, mask), RET 8; no call, no global. The fixture is a real binary search tree
// of 0..7 nodes (parent +1, left +5, right +9, value pointer +0x19) hung under a head sentinel (root +1, leftmost +5, rightmost +9) inside ONE arena together with the value blocks (flag
// dword at +0x20); `key` is a value pointer of the tree (found at a random position), a foreign pointer (not found) or a random one; `mask` is 0 or random bits (the flag test).
#include "lab.h"
#include "../../src/engine/FUN_005e5a10.cpp"

namespace {
constexpr uint32_t k5a10_NodeOff = 0x40, k5a10_ValOff = 0x240, k5a10_ValSize = 0x30;
alignas(16) uint8_t k5a10_arena[0x400];
alignas(16) uint8_t k5a10_self[0x20];
uint32_t k5a10_addr(uint32_t off) { return (uint32_t)(uintptr_t)(k5a10_arena + off); }
uint32_t k5a10_rd(uint32_t off) { uint32_t v; std::memcpy(&v, k5a10_arena + off, 4); return v; }
void k5a10_wr(uint32_t off, uint32_t v) { std::memcpy(k5a10_arena + off, &v, 4); }
} // namespace

LAB_TEST(0x005E5A10, 110, FUN_005e5a10) {
    typedef uint32_t(__fastcall * Fn)(void*, void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x005E5A10;
    lab::Scene sc;
    sc.add(k5a10_arena, sizeof k5a10_arena);
    sc.add(k5a10_self, sizeof k5a10_self);

    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, k5a10_arena, sizeof k5a10_arena);
        lab::fill(c.rng, k5a10_self, sizeof k5a10_self);
        const int n = (int)(c.rng.u32() % 8);
        uint32_t key[8];
        for (int k = 0; k < n; ++k) key[k] = c.rng.u32();
        // head at arena+0; nodes at NodeOff + 0x20*k
        const uint32_t head = k5a10_addr(0);
        int root = -1, leftmost = -1, rightmost = -1;
        auto node = [&](int k) { return k5a10_addr(k5a10_NodeOff + 0x20u * (uint32_t)k); };
        auto noff = [&](int k) { return k5a10_NodeOff + 0x20u * (uint32_t)k; };
        for (int k = 0; k < n; ++k) {
            k5a10_wr(noff(k) + 5, 0);
            k5a10_wr(noff(k) + 9, 0);
            k5a10_wr(noff(k) + 0x19, k5a10_addr(k5a10_ValOff + k5a10_ValSize * (uint32_t)k));
            if (root < 0) { root = k; k5a10_wr(noff(k) + 1, head); continue; }
            int cur = root;
            for (;;) {
                const bool left = key[k] < key[cur];
                const uint32_t slot = noff(cur) + (left ? 5u : 9u);
                if (k5a10_rd(slot) == 0) { k5a10_wr(slot, node(k)); k5a10_wr(noff(k) + 1, node(cur)); break; }
                for (int q = 0; q < n; ++q) if (node(q) == k5a10_rd(slot)) { cur = q; break; }
            }
        }
        if (n == 0) {
            k5a10_wr(1, 0); k5a10_wr(5, head); k5a10_wr(9, head);
        } else {
            leftmost = root; while (k5a10_rd(noff(leftmost) + 5)) for (int q = 0; q < n; ++q) if (node(q) == k5a10_rd(noff(leftmost) + 5)) { leftmost = q; break; }
            rightmost = root; while (k5a10_rd(noff(rightmost) + 9)) for (int q = 0; q < n; ++q) if (node(q) == k5a10_rd(noff(rightmost) + 9)) { rightmost = q; break; }
            k5a10_wr(1, node(root)); k5a10_wr(5, node(leftmost)); k5a10_wr(9, node(rightmost));
        }
        lab::put32(k5a10_self, 1, head);
        uint32_t keyArg;
        switch (c.rng.u32() % 4) {
            case 0: keyArg = (n > 0) ? k5a10_addr(k5a10_ValOff + k5a10_ValSize * (c.rng.u32() % (uint32_t)n)) : 0x1234u; break;
            case 1: keyArg = k5a10_addr(k5a10_ValOff + k5a10_ValSize * 7u); break;   // a value block of no node
            case 2: keyArg = c.rng.u32(); break;
            default: keyArg = (n > 0) ? k5a10_addr(k5a10_ValOff + k5a10_ValSize * (uint32_t)(n - 1)) : 0u; break;
        }
        uint32_t mask = 0;
        switch (c.rng.u32() % 3) {
            case 0: mask = 0; break;
            case 1: mask = c.rng.u32() | 1u; break;
            default: mask = 0xFFFFFFFFu; break;
        }
        // flag dwords: with mask == all ones a zero flag skips the node (and a non-zero one keeps it)
        for (int k = 0; k < n; ++k) if (c.rng.u32() % 4 == 0) k5a10_wr(k5a10_ValOff + k5a10_ValSize * (uint32_t)k + 0x20, 0);
        lab::Both(c, sc, c.rng.u32(),
                  [&] { return original(k5a10_self, nullptr, keyArg, mask); },
                  [&] { return h2::impl::FUN_005e5a10(k5a10_self, nullptr, keyArg, mask); });
    }
}
