// Differential test: ZWINOBJSPRITEHOLDER_vf027 (0x0041BB80) against the original code. The two direct calls 0x0041BCB0 (unlink: thiscall, 1 stack arg) and 0x0041BC20 (link before
// `pos`: thiscall, 2 stack args) are mocked: they log `this` and their arguments (the node, and the list position the search found) and return random full EAX values; the result of
// the second one must come back unchanged. The sorted-list search is driven over lists of 0..7 nodes with small signed keys (equal primary keys decided by the secondary key),
// INT_MIN / INT_MAX keys, the node under test inside or outside the list, and empty lists. The node's key store (node+8) shows up in the post-state.
// Not driven: `node+8 == &stack argument` (the original then skips the store, which would write the value onto itself: a no-op).
#include "lab.h"
#include "callmock.h"
#include "../../src/ui/ZWINOBJSPRITEHOLDER_vf027.cpp"

LAB_TEST(0x0041BB80, 83, ZWINOBJSPRITEHOLDER_vf027) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, int32_t);
    const Fn original = (Fn)0x0041BB80;
    lab::CallMocks cm;
    cm.mock(0x0041BCB0, (void*)&lab::MockU32<0x0041BCB0, uint32_t>::fn);
    cm.mock(0x0041BC20, (void*)&lab::MockU32<0x0041BC20, uint32_t, uint32_t>::fn);
    cm.sites({0x0041BBBF, 0x0041BBC8});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xA20], nodes[8][0x20], extra[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(nodes, sizeof nodes);
    sc.add(extra, sizeof extra);
    for (int i = 0; i < 12000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, nodes, sizeof nodes);
        lab::fill(c.rng, extra, sizeof extra);
        const uint32_t n = c.rng.below(9) == 0 ? 0 : 1 + c.rng.below(7);                      // 0..7 list nodes (empty list now and then)
        uint32_t order[8] = {0, 1, 2, 3, 4, 5, 6, 7};
        for (uint32_t k = 7; k > 0; --k) { const uint32_t j = c.rng.below(k + 1); const uint32_t t = order[k]; order[k] = order[j]; order[j] = t; }
        const uint32_t keyMode = c.rng.below(4);
        int32_t keyOf[8], secOf[8];
        for (uint32_t k = 0; k < n; ++k) {
            uint8_t* nd = nodes[order[k]];
            switch (keyMode) {
                case 0: keyOf[k] = (int32_t)c.rng.below(5) - 2; secOf[k] = (int32_t)c.rng.below(5) - 2; break;           // many equal keys
                case 1: keyOf[k] = (int32_t)k - 3; secOf[k] = (int32_t)c.rng.below(3) - 1; break;                          // ascending
                case 2: { static const int32_t e[] = {INT32_MIN, INT32_MAX, -1, 0, 1, INT32_MIN + 1, INT32_MAX - 1}; keyOf[k] = e[c.rng.below(7)]; secOf[k] = e[c.rng.below(7)]; } break;
                default: keyOf[k] = (int32_t)c.rng.u32(); secOf[k] = (int32_t)c.rng.u32(); break;
            }
            lab::put32(nd, 4, (uint32_t)secOf[k]);
            lab::put32(nd, 8, (uint32_t)keyOf[k]);
            lab::putp(nd, 0xC, k == 0 ? nullptr : (void*)nodes[order[k - 1]]);
            lab::putp(nd, 0x10, k + 1 == n ? nullptr : (void*)nodes[order[k + 1]]);
        }
        lab::putp(self, 0xA04, n == 0 ? nullptr : (void*)nodes[order[0]]);
        // the node being (re)inserted: a list member or a loose node; its secondary key is chosen around the list's values
        uint8_t* node = (n != 0 && c.rng.coin()) ? nodes[order[c.rng.below(n)]] : extra;
        int32_t key;
        if (n != 0 && c.rng.below(4) != 0) {
            const uint32_t k = c.rng.below(n);
            key = keyOf[k] + (int32_t)c.rng.below(3) - 1;                                       // equal to / just around a list key
            if (c.rng.below(8) == 0) key = keyOf[k];
            if (keyMode == 2 && c.rng.below(3) == 0) key = (c.rng.coin() ? INT32_MIN : INT32_MAX);
            if (c.rng.below(2) == 0) lab::put32(node, 4, (uint32_t)(secOf[k] + (int32_t)c.rng.below(3) - 1));
        } else {
            key = (keyMode == 0) ? (int32_t)c.rng.below(7) - 3 : (int32_t)c.rng.u32();
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, node, key); }, [&] { return h2::impl::ZWINOBJSPRITEHOLDER_vf027(self, nullptr, node, key); });
    }
}
