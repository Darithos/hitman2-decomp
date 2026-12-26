// Differential test: FUN_00429b90 (0x00429B90, __thiscall(idx, src, n), RET 12) against the original code. this: a block whose dword at +0x1D (unaligned) points to a table of node pointers; nodes are 16-byte
// records {+0 +4 +8 payload, +0xC next}. Direct callee 0x005C1BA0 (__thiscall, no stack argument, plain RET; mocked at the 3 sites 0x00429BAF / 0x00429BE1 / 0x00429C4B) logs ECX as an offset from `this`
// (expected this+4) and returns a node from a static pool or null (about 1/4). Source array of 8 dwords, n = 0..8; chains of 0..2 nodes with random fill state (+4/+0/+8 zero or not). EAX compared in full;
// table / node / pool bytes by the Scene.
// LIMIT: the real allocator 0x005C1BA0 is not run.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00429b90.cpp"

namespace {
uint8_t* gSelf = nullptr;
uint32_t __fastcall k9b90_Alloc(void* ecx, void*) {
    lab::rec(0x005C1BA0, (const void*)((uint8_t*)ecx - (uint8_t*)gSelf));
    return (uint32_t)(uintptr_t)lab::retPtr();
}
}

LAB_TEST(0x00429B90, 244, FUN_00429b90) {
    typedef uint32_t(__fastcall * Fn)(void*, void*, uint32_t, const uint32_t*, uint32_t);
    const Fn original = (Fn)0x00429B90;
    lab::CallMocks cm;
    cm.mock(0x005C1BA0, (void*)&k9b90_Alloc);
    cm.sites({0x00429BAF, 0x00429BE1, 0x00429C4B});
    if (!cm.ok()) c.fail("call mocks not set up");
    static alignas(16) uint8_t self[0x60];
    static alignas(16) uint32_t table[4];
    static alignas(16) uint8_t nodes[3][16];     // pre-linked chain material
    static alignas(16) uint8_t pool[5][16];      // allocator results
    static alignas(16) uint32_t src[8];
    gSelf = self;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(table, sizeof table);
    for (auto& n : nodes) sc.add(n, sizeof n);
    for (auto& n : pool) sc.add(n, sizeof n);
    sc.add(src, sizeof src);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, table, sizeof table);
        for (auto& n : nodes) lab::fill(c.rng, n, sizeof n);
        for (auto& n : pool) lab::fill(c.rng, n, sizeof n);
        lab::fill(c.rng, src, sizeof src);
        // unaligned table pointer at this+0x1D
        lab::putp(self, 0x1D, table);
        const uint32_t idx = c.rng.below(4);
        const uint32_t chain = c.rng.below(4);              // 0: empty slot, 1..3 nodes
        for (uint32_t k = 0; k < 4; ++k) lab::put32(table, 0, 0);
        table[idx] = 0;
        if (chain > 0) {
            table[idx] = (uint32_t)(uintptr_t)nodes[0];
            for (uint32_t k = 0; k < chain; ++k) {
                lab::putp(nodes[k], 0xC, k + 1 < chain ? (void*)nodes[k + 1] : nullptr);
                if (c.rng.below(3) == 0) lab::put32(nodes[k], 0, 0);
                if (c.rng.below(3) == 0) lab::put32(nodes[k], 4, 0);
                if (k + 1 == chain) { if (c.rng.below(2)) lab::put32(nodes[k], 8, 0); }
                else if (c.rng.below(2)) lab::put32(nodes[k], 8, 0);
            }
        }
        lab::g_retPtrs.clear();
        for (auto& n : pool) lab::g_retPtrs.push_back(n);
        lab::g_retPtrs.push_back(nullptr);
        const uint32_t n = c.rng.below(9);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, nullptr, idx, src, n); }, [&] { return h2::impl::FUN_00429b90(self, nullptr, idx, src, n); });
    }
}
