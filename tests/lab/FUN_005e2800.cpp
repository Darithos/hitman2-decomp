// Differential test: FUN_005e2800 (0x005E2800) against the original code: red-black tree erase + rebalance; TRUE REGISTER CONVENTION (ECX = the node, EDX = the cell
// holding the root pointer), two stack arguments (the leftmost / rightmost cells), RET 8; EAX = the node to free (full EAX compared).
// Each case builds a VALID red-black tree (1..19 nodes, random keys inserted by a reference RB insert in this file, then random black-height preserving recolours so
// all-black stretches occur) in one arena with the layout the game uses (colour byte +0, parent +1, left +5, right +9; the other bytes random), plus a header node
// whose +1 / +5 / +9 are the root / leftmost / rightmost cells, exactly as the only caller 0x005E2510 passes them (EDX = header+1, args header+5 / header+9: the three
// cells alias the header node). The erased node is random (root, leaves, one-child and two-children nodes: every rebalancing case left and right occurs).
// Variants: 0 / 1 the leftmost / rightmost cell forced to hold the erased node; 2 the replacement child coloured 2 instead of 0 (the original tests `!= 1` there);
// 3 / 4 a red one-child node spliced above a subtree and named by the leftmost / rightmost cell (drives the min / max walks below the replacement, no rebalance);
// 5 / 6 / 7 an erased node whose first rebalancing step is the near-nephew rotation, with the root cell naming the sibling (5), the sibling's parent field naming
// another node (6), the red near nephew given an inner child (7): the only ways to reach the `s == [root]` / "s is not its parent's right (left) child" stores and
// the inner-child relink of that rotation (inconsistent links; the rest of the run stays on non-null nodes).
// Valid trees otherwise: on an unbalanced tree the original dereferences a null sibling (no fault is driven). The lab compares the arena (every node, the header).
#include "lab.h"
#include "../../src/engine/FUN_005e2800.cpp"

namespace {
constexpr int kE28Max = 20;
constexpr uint32_t kE28S = 0x10;
alignas(16) uint8_t g_e28_arena[(kE28Max + 1) * kE28S];     // node 0 = header, nodes 1..N
struct E28Tree {
    int n = 0, root = -1;
    int key[kE28Max + 1], par[kE28Max + 1], lft[kE28Max + 1], rgt[kE28Max + 1];
    uint8_t col[kE28Max + 1];                               // 0 red, 1 black
    void rotL(int x) {
        const int y = rgt[x];
        rgt[x] = lft[y];
        if (lft[y] >= 0) par[lft[y]] = x;
        par[y] = par[x];
        if (par[x] < 0) root = y; else if (x == lft[par[x]]) lft[par[x]] = y; else rgt[par[x]] = y;
        lft[y] = x;
        par[x] = y;
    }
    void rotR(int x) {
        const int y = lft[x];
        lft[x] = rgt[y];
        if (rgt[y] >= 0) par[rgt[y]] = x;
        par[y] = par[x];
        if (par[x] < 0) root = y; else if (x == rgt[par[x]]) rgt[par[x]] = y; else lft[par[x]] = y;
        rgt[y] = x;
        par[x] = y;
    }
    void insert(int k) {
        const int z = ++n;
        key[z] = k; lft[z] = rgt[z] = -1; col[z] = 0;
        int y = -1, x = root;
        while (x >= 0) { y = x; x = (k < key[x]) ? lft[x] : rgt[x]; }
        par[z] = y;
        if (y < 0) root = z; else if (k < key[y]) lft[y] = z; else rgt[y] = z;
        int q = z;
        while (par[q] >= 0 && col[par[q]] == 0) {
            const int p = par[q], g = par[p];
            if (p == lft[g]) {
                const int u = rgt[g];
                if (u >= 0 && col[u] == 0) { col[p] = 1; col[u] = 1; col[g] = 0; q = g; continue; }
                if (q == rgt[p]) { q = p; rotL(q); }
                col[par[q]] = 1; col[par[par[q]]] = 0; rotR(par[par[q]]);
            } else {
                const int u = lft[g];
                if (u >= 0 && col[u] == 0) { col[p] = 1; col[u] = 1; col[g] = 0; q = g; continue; }
                if (q == lft[p]) { q = p; rotR(q); }
                col[par[q]] = 1; col[par[par[q]]] = 0; rotL(par[par[q]]);
            }
        }
        col[root] = 1;
    }
    // Black-height preserving recolour: a black node whose two children are red becomes red (the root stays black) and its children black, when its parent is black.
    void flip(int b) {
        if (col[b] != 1 || lft[b] < 0 || rgt[b] < 0 || col[lft[b]] != 0 || col[rgt[b]] != 0) return;
        if (par[b] >= 0 && col[par[b]] != 1) return;
        if (par[b] >= 0) col[b] = 0;
        col[lft[b]] = 1;
        col[rgt[b]] = 1;
    }
    // Does erasing z reach the "near nephew red" rotation in the FIRST rebalancing iteration? s = x's sibling, left = x is the left child.
    bool nearCase(int z, int& s, bool& left) const {
        int y = z, x, xp;
        if (lft[z] >= 0 && rgt[z] >= 0) { y = rgt[z]; while (lft[y] >= 0) y = lft[y]; }
        if (col[y] != 1) return false;
        if (y == z) {
            x = lft[z] < 0 ? rgt[z] : lft[z];
            xp = par[z];
            if (xp < 0) return false;
            left = (z == lft[xp]);
            s = left ? rgt[xp] : lft[xp];
        } else if (y == rgt[z]) {
            x = rgt[y]; xp = y; left = false; s = lft[z];
        } else {
            x = rgt[y]; xp = par[y]; left = true; s = rgt[xp];
        }
        if (x >= 0 || s < 0 || col[s] != 1) return false;
        const int nearN = left ? lft[s] : rgt[s], farN = left ? rgt[s] : lft[s];
        return nearN >= 0 && col[nearN] == 0 && (farN < 0 || col[farN] == 1);
    }
};
uint8_t* e28_Node(int i) { return g_e28_arena + i * kE28S; }
uint32_t e28_Ptr(int i) { return i < 0 ? 0u : (uint32_t)(uintptr_t)e28_Node(i); }
} // namespace

LAB_TEST(0x005E2800, 932, FUN_005e2800) {
    typedef void*(__fastcall * Fn)(void*, void*, void*, void*);
    const Fn original = (Fn)0x005E2800;
    lab::Scene sc;
    sc.add(g_e28_arena, sizeof g_e28_arena);
    for (int i = 0; i < 12000; ++i) {
        E28Tree t;
        const int n = 1 + (int)c.rng.below(kE28Max - 1);      // one arena node left for the spliced node of variants 3 / 4
        for (int k = 0; k < n; ++k) t.insert((int)c.rng.below(64));
        const int flips = (int)c.rng.below((uint32_t)(2 * n + 1));
        for (int k = 0; k < flips; ++k) t.flip(1 + (int)c.rng.below((uint32_t)n));
        const uint32_t v = c.rng.below(12);
        int zi = 1 + (int)c.rng.below((uint32_t)n);
        int sib = -1;
        bool sibLeft = false;
        if (v == 5 || v == 6 || v == 7) {                               // pick a node whose erasure rotates about the sibling first
            const int start = zi;
            for (int k = 0; k < n; ++k) {
                const int cand = 1 + (start - 1 + k) % n;
                if (t.nearCase(cand, sib, sibLeft)) { zi = cand; break; }
                sib = -1;
            }
        }
        int spliceSub = -1;
        if (v == 3 || v == 4) {                               // splice a red one-child node z above a subtree that has a child on the walked side
            for (int k = 1; k <= n; ++k) {
                const int cand = 1 + (zi - 1 + k) % n;
                if ((v == 3 ? t.lft[cand] : t.rgt[cand]) >= 0) { spliceSub = cand; break; }
            }
            if (spliceSub >= 0) {
                const int zn = n + 1, p = t.par[spliceSub];
                t.key[zn] = 0;
                t.col[zn] = 0;
                t.par[zn] = p;
                t.lft[zn] = v == 3 ? -1 : spliceSub;
                t.rgt[zn] = v == 3 ? spliceSub : -1;
                if (p < 0) t.root = zn; else if (t.lft[p] == spliceSub) t.lft[p] = zn; else t.rgt[p] = zn;
                t.par[spliceSub] = zn;
                t.n = zn;
                zi = zn;
            }
        }
        const int nn = t.n;
        lab::fill(c.rng, g_e28_arena, sizeof g_e28_arena);
        uint8_t* const hdr = e28_Node(0);
        int mn = t.root, mx = t.root;
        while (t.lft[mn] >= 0) mn = t.lft[mn];
        while (t.rgt[mx] >= 0) mx = t.rgt[mx];
        for (int k = 1; k <= nn; ++k) {
            uint8_t* const nd = e28_Node(k);
            nd[0] = t.col[k];
            lab::put32(nd, 1, t.par[k] < 0 ? e28_Ptr(0) : e28_Ptr(t.par[k]));
            lab::put32(nd, 5, e28_Ptr(t.lft[k]));
            lab::put32(nd, 9, e28_Ptr(t.rgt[k]));
        }
        lab::put32(hdr, 1, e28_Ptr(t.root));
        lab::put32(hdr, 5, e28_Ptr(mn));
        lab::put32(hdr, 9, e28_Ptr(mx));
        if (v == 0 || (v == 3 && spliceSub >= 0)) lab::put32(hdr, 5, e28_Ptr(zi));
        if (v == 1 || (v == 4 && spliceSub >= 0)) lab::put32(hdr, 9, e28_Ptr(zi));
        if (v == 2) {                                        // the replacement child of a one-child node coloured 2 (a "red" that is not 0)
            const int ch = t.lft[zi] < 0 ? t.rgt[zi] : (t.rgt[zi] < 0 ? t.lft[zi] : -1);
            if (ch >= 0 && t.col[ch] == 0) e28_Node(ch)[0] = 2;
        }
        if (v == 5 && sib >= 0) lab::put32(hdr, 1, e28_Ptr(sib));       // the root cell names the sibling (drives `s == [root]` of the sibling rotation)
        if (v == 6 && sib >= 0) {                                       // the sibling's parent field names another node (drives the "not my parent's child" store)
            int other = 1 + (int)c.rng.below((uint32_t)nn);
            if (other == t.par[sib]) other = 0;
            lab::put32(e28_Node(sib), 1, e28_Ptr(other));
        }
        if (v == 7 && sib >= 0) {                                       // the red near nephew gets an inner child (moved to the sibling by the rotation)
            const int nearN = sibLeft ? t.lft[sib] : t.rgt[sib];
            lab::put32(e28_Node(nearN), sibLeft ? 9 : 5, e28_Ptr(1 + (int)c.rng.below((uint32_t)nn)));
        }
        uint8_t* const z = e28_Node(zi);
        lab::Both(c, sc, c.rng.u32(),
                  [&] { return (uint32_t)(uintptr_t)original(z, hdr + 1, hdr + 5, hdr + 9); },
                  [&] { return (uint32_t)(uintptr_t)h2::impl::FUN_005e2800(z, hdr + 1, hdr + 5, hdr + 9); });
    }
}
