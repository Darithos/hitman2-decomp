// Differential test: FUN_005e5710 (0x005E5710, __thiscall, no stack args, plain RET). The callee 0x005E5770 (thiscall RET 0, random result) is mocked. The test builds a random binary tree of
// 0..9 nodes (parent +1, left +5, right +9, value +0x19, all unaligned) under a header node whose +5 is the leftmost node, +1 the root, +9 the rightmost. LIMIT: the real callee never runs.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005e5710.cpp"

namespace {
alignas(16) uint8_t g_nodes[10][0x30], g_hdr[0x30];
uint32_t build(lab::Rng& r, int lo, int hi, uint32_t parent) {   // nodes lo..hi-1; returns the subtree root address (0 when empty)
    if (lo >= hi) return 0;
    const int k = lo + (int)r.below((uint32_t)(hi - lo));
    uint8_t* n = g_nodes[k];
    const uint32_t me = (uint32_t)(uintptr_t)n;
    const uint32_t l = build(r, lo, k, me), rt = build(r, k + 1, hi, me);
    memcpy(n + 1, &parent, 4);
    memcpy(n + 5, &l, 4);
    memcpy(n + 9, &rt, 4);
    return me;
}
}

LAB_TEST(0x005E5710, 95, FUN_005e5710) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005E5710;
    lab::CallMocks cm;
    cm.mock(0x005E5770, (void*)&lab::MockU32<0x005E5770>::fn);
    cm.sites({0x005E5727});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(g_hdr, sizeof g_hdr);
    for (auto& n : g_nodes) sc.add(n, sizeof n);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, g_hdr, sizeof g_hdr);
        for (auto& n : g_nodes) lab::fill(c.rng, n, sizeof n);
        const int cnt = (int)c.rng.below(10);
        const uint32_t hdr = (uint32_t)(uintptr_t)g_hdr;
        const uint32_t root = build(c.rng, 0, cnt, hdr);
        uint32_t left = hdr, right = hdr;
        if (root) {
            left = root; right = root;
            for (uint32_t x = root; x; memcpy(&x, (void*)(uintptr_t)(x + 5), 4)) left = x;
            for (uint32_t x = root; x; memcpy(&x, (void*)(uintptr_t)(x + 9), 4)) right = x;
        }
        memcpy(g_hdr + 1, &root, 4);
        memcpy(g_hdr + 5, &left, 4);
        memcpy(g_hdr + 9, &right, 4);
        memcpy(self + 1, &hdr, 4);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005e5710(self, nullptr); });
    }
}
