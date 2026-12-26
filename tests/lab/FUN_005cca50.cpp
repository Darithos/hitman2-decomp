// Differential test: FUN_005cca50 (0x005CCA50) against the original code. 0x005CC740 (__thiscall, RET 4, writes all of EAX)
// is mocked at 0x005CCA5A (logs ECX and the node, returns a scripted EAX). Each case builds a random binary tree of 1..16 nodes
// in one pool (consistent parent / child links, random colours, nil sentinel black), hangs the root either under the nil
// sentinel (this->0x08; then nil->left = root and the root's colour is random) or under a black header node, and inserts a random
// node (sometimes the root). The pool, the tree object and EAX are compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005cca50.cpp"

namespace {
const size_t kRbStride = 0x20;
const int kRbNil = 16, kRbHdr = 17;
uint8_t* RbNode(uint8_t* pool, int i) { return pool + i * kRbStride; }
} // namespace

LAB_TEST(0x005CCA50, 419, FUN_005cca50) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)(uintptr_t)0x005CCA50;
    lab::CallMocks cm;
    cm.mock(0x005CC740, (void*)&lab::MockU32<0x005CC740, uint32_t>::fn);
    cm.sites({0x005CCA5A});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t pool[18 * 0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(pool, sizeof pool);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, pool, sizeof pool);
        uint8_t* nil = RbNode(pool, kRbNil);
        uint8_t* hdr = RbNode(pool, kRbHdr);
        const int n = 1 + (int)c.rng.below(16);
        for (int k = 0; k < n; ++k) {
            uint8_t* q = RbNode(pool, k);
            lab::putp(q, 0x04, nil);
            lab::putp(q, 0x08, nil);
            q[0x10] = (uint8_t)(c.rng.below(5) < 3 ? 1 : 0);
        }
        for (int k = 1; k < n; ++k) {                       // attach node k below a random leaf position
            uint8_t* cur = RbNode(pool, 0);
            for (;;) {
                const size_t side = c.rng.below(2) ? 0x08 : 0x04;
                uint8_t* nx = (uint8_t*)(uintptr_t)lab::get32(cur, side);
                if (nx == nil) {
                    lab::putp(cur, side, RbNode(pool, k));
                    lab::putp(RbNode(pool, k), 0x00, cur);
                    break;
                }
                cur = nx;
            }
        }
        uint8_t* root = RbNode(pool, 0);
        lab::putp(nil, 0x00, nil);
        lab::putp(nil, 0x04, nil);
        lab::putp(nil, 0x08, nil);
        nil[0x10] = 0;
        const bool underNil = c.rng.below(6) == 0;
        if (underNil) {
            lab::putp(root, 0x00, nil);
            lab::putp(nil, 0x04, root);
        } else {
            root[0x10] = 0;
            lab::putp(root, 0x00, hdr);
            lab::putp(hdr, 0x00, nil);
            const uint32_t h = c.rng.below(3);
            lab::putp(hdr, 0x04, h == 1 ? nil : root);
            lab::putp(hdr, 0x08, h == 0 ? nil : root);
            hdr[0x10] = 0;
        }
        if (underNil && c.rng.below(2)) lab::putp(nil, 0x04, nil);   // root red under nil: the right-hand case at the root
        lab::putp(self, 0x04, root);
        lab::putp(self, 0x08, nil);
        uint8_t* x = RbNode(pool, (c.rng.below(8) == 0) ? 0 : (int)c.rng.below((uint32_t)n));
        if (c.rng.below(10) == 0) {
            // Aliased (cyclic) shape: g = root (black), p = a red child of g, the uncle black, x = p's inner child whose
            // inner link points back at p. Only such a cycle reaches +0x8C / +0x126 (p is no longer its parent's
            // child after the first rotation's writes); the original's own code runs on it, so it is driven, not waived.
            const bool left = c.rng.below(2) == 0;
            uint8_t *g = RbNode(pool, 0), *p = RbNode(pool, 1), *xx = RbNode(pool, 2), *u = RbNode(pool, 3);
            const size_t in = left ? 0x04 : 0x08, out = left ? 0x08 : 0x04;
            lab::putp(g, in, p);   lab::putp(g, out, u);  g[0x10] = 0;
            lab::putp(p, 0x00, g); lab::putp(p, in, nil); lab::putp(p, out, xx); p[0x10] = 1;
            lab::putp(xx, 0x00, p); lab::putp(xx, in, p); lab::putp(xx, out, nil);
            lab::putp(u, 0x00, g); lab::putp(u, 0x04, nil); lab::putp(u, 0x08, nil); u[0x10] = 0;
            lab::putp(nil, 0x04, nil);
            lab::putp(g, 0x00, hdr);
            lab::putp(hdr, 0x00, nil); lab::putp(hdr, 0x04, g); lab::putp(hdr, 0x08, g); hdr[0x10] = 0;
            x = xx;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, x); }, [&] { return h2::impl::FUN_005cca50(self, nullptr, x); });
    }
}
