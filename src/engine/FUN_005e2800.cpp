// FUN_005e2800 -- 0x005E2800 -- opaquetype_usertype.cpp: red-black tree erase-and-rebalance (the Dinkumware `_Rbtree::erase` helper of a map whose nodes pack colour at +0
// (byte; 0 = red, 1 = black), parent +1, left +5, right +9). Unlinks `node` from the tree (two children: its in-order successor y takes its place and the two swap
// colours), updates the cells holding the root, the leftmost and the rightmost node, then runs the rebalancing loop (rotations and recolouring) when the removed
// colour was not red. Returns the node the caller must free (the erased node itself, which after the two-children swap carries the successor's old colour).
//
//   void* __fastcall FUN_005e2800(void* node /*ECX*/, void* rootCell /*EDX*/, void* minCell, void* maxCell);    // RET 8
//   TRUE REGISTER CONVENTION: ECX (the node) and EDX (the address of the cell holding the root pointer, `cmp [edx],ecx`) are both read before written; two stack
//   arguments (the cells holding the leftmost and the rightmost node), popped by `RET 8`. The only caller 0x005E2510 (call at 0x005E25D3) loads ECX = the node,
//   EDX = header+1 and pushes header+9 / header+5 (the header node's parent / left / right fields: the three cells alias the header node).
//   EAX at the RET = the node to free (the original's [esp+0x10] slot: the erased node, or, on the unreachable y == node path, y), written on every path.
//
// Every memory access keeps the original's order (the fields re-read after a store are re-read here too: nodes, the header cells and the colours may alias).
// No call, no global. Alignment filler inside the size NOT reproduced: pad 0x005E284C(4 bytes, `lea esp,[esp]`, executed in the successor walk).
// Verified in the function lab (tests/lab/FUN_005e2800.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
inline uint8_t* FUN_005e2800_P(const uint8_t* n, uintptr_t off) { return static_cast<uint8_t*>(h2::rdp(n, off)); }
inline void FUN_005e2800_W(uint8_t* n, uintptr_t off, const void* v) { h2::wr<uint32_t>(n, off, (uint32_t)(uintptr_t)v); }
inline uint32_t FUN_005e2800_R(const uint8_t* n, uintptr_t off) { return h2::rd<uint32_t>(n, off); }
} // namespace

void* __fastcall FUN_005e2800(void* nodeArg, void* rootArg, void* minArg, void* maxArg) {
    auto P = FUN_005e2800_P;
    auto W = FUN_005e2800_W;
    auto R = FUN_005e2800_R;
    uint8_t* const z = static_cast<uint8_t*>(nodeArg);
    uint8_t* const root = static_cast<uint8_t*>(rootArg);       // the cell holding the root pointer
    uint8_t* ret = z;                                            // [esp+0x10]
    uint8_t* x;                                                  // EAX: the node that takes the removed node's place (may be null)
    uint8_t* xp;                                                 // ESI: x's parent

    uint8_t* const zl = P(z, 5);
    bool twoChildren = false;
    if (zl == nullptr) {
        x = P(z, 9);
    } else {
        uint8_t* const zr = P(z, 9);
        if (zr == nullptr) {
            x = zl;
        } else {
            uint8_t* y = zr;                                     // the successor: leftmost node of the right subtree
            ret = y;
            for (uint8_t* n = P(y, 5); n != nullptr; n = P(y, 5)) {
                y = n;
                ret = y;
            }
            x = P(y, 9);
            twoChildren = (y != z);
        }
    }

    if (!twoChildren) {
        // 0x005E281B: node has at most one child; x replaces it.
        xp = P(ret, 1);
        if (x != nullptr) W(x, 1, xp);
        if (P(root, 0) == z) {
            W(root, 0, x);
        } else {
            uint8_t* const p = P(z, 1);
            if (P(p, 5) == z) W(p, 5, x);
            else W(p, 9, x);
        }
        uint8_t* const minCell = static_cast<uint8_t*>(minArg);
        if (P(minCell, 0) == z) {
            if (R(z, 9) == 0) {
                W(minCell, 0, P(z, 1));
            } else {
                uint8_t* n = x;
                for (uint8_t* m = P(x, 5); m != nullptr; m = P(n, 5)) n = m;
                W(minCell, 0, n);
            }
        }
        uint8_t* const maxCell = static_cast<uint8_t*>(maxArg);
        if (P(maxCell, 0) == z) {
            if (R(z, 5) == 0) {
                W(maxCell, 0, P(z, 1));
            } else {
                uint8_t* n = x;
                for (uint8_t* m = P(x, 9); m != nullptr; m = P(n, 9)) n = m;
                W(maxCell, 0, n);
            }
        }
    } else {
        // 0x005E2864: the successor y (= ret) takes node's place.
        uint8_t* const y = ret;
        W(zl, 1, y);
        W(y, 5, P(z, 5));
        if (y == P(z, 9)) {
            xp = y;
        } else {
            xp = P(y, 1);
            if (x != nullptr) W(x, 1, xp);
            W(P(y, 1), 5, x);
            W(y, 9, P(z, 9));
            W(P(z, 9), 1, y);
        }
        if (P(root, 0) == z) {
            W(root, 0, y);
        } else {
            uint8_t* const p = P(z, 1);
            if (P(p, 5) == z) W(p, 5, y);
            else W(p, 9, y);
        }
        W(y, 1, P(z, 1));
        const uint8_t cz = z[0];
        const uint8_t cy = y[0];
        y[0] = cz;
        z[0] = cy;
        ret = z;
    }

    // 0x005E292D: rebalance when the removed colour is not red (0).
    if (ret[0] == 0) return ret;
    while (x != P(root, 0)) {
        if (x != nullptr && x[0] != 1) break;
        uint8_t* s = P(xp, 5);
        if (x == s) {
            // x is the left child; s = its sibling on the right.
            s = P(xp, 9);
            if (s[0] == 0) {                                     // red sibling: recolour, rotate left about xp
                s[0] = 1;
                s = P(xp, 9);
                xp[0] = 0;
                W(xp, 9, P(s, 5));
                if (uint8_t* t = P(s, 5)) W(t, 1, xp);
                W(s, 1, P(xp, 1));
                if (xp == P(root, 0)) {
                    W(root, 0, s);
                } else {
                    uint8_t* const p = P(xp, 1);
                    if (xp == P(p, 5)) W(p, 5, s);
                    else W(p, 9, s);
                }
                W(s, 5, xp);
                W(xp, 1, s);
                s = P(xp, 9);
            }
            uint8_t* const sl = P(s, 5);
            uint8_t* sr;
            if ((sl == nullptr || sl[0] == 1) && ((sr = P(s, 9)) == nullptr || sr[0] == 1)) {
                s[0] = 0;                                        // both nephews black: recolour, move up
                x = xp;
                xp = P(xp, 1);
                continue;
            }
            sr = P(s, 9);
            if (sr == nullptr || sr[0] == 1) {                   // near (left) nephew red: rotate right about s
                if (uint8_t* t = P(s, 5)) t[0] = 1;
                uint8_t* const l = P(s, 5);
                s[0] = 0;
                W(s, 5, P(l, 9));
                if (uint8_t* t = P(l, 9)) W(t, 1, s);
                W(l, 1, P(s, 1));
                if (s == P(root, 0)) {
                    W(root, 0, l);
                } else {
                    uint8_t* const p = P(s, 1);
                    if (s == P(p, 9)) W(p, 9, l);
                    else W(p, 5, l);
                }
                W(l, 9, s);
                W(s, 1, l);
                s = P(xp, 9);
            }
            s[0] = xp[0];                                        // far nephew red: rotate left about xp, done
            xp[0] = 1;
            if (uint8_t* t = P(s, 9)) t[0] = 1;
            uint8_t* const s2 = P(xp, 9);
            W(xp, 9, P(s2, 5));
            if (uint8_t* t = P(s2, 5)) W(t, 1, xp);
            W(s2, 1, P(xp, 1));
            if (xp == P(root, 0)) {
                W(root, 0, s2);
            } else {
                uint8_t* const p = P(xp, 1);
                if (xp == P(p, 5)) W(p, 5, s2);
                else W(p, 9, s2);
            }
            W(s2, 5, xp);
            W(xp, 1, s2);
            break;
        } else {
            // x is the right child; s = its sibling on the left.
            if (s[0] == 0) {                                     // red sibling: recolour, rotate right about xp
                s[0] = 1;
                s = P(xp, 5);
                xp[0] = 0;
                W(xp, 5, P(s, 9));
                if (uint8_t* t = P(s, 9)) W(t, 1, xp);
                W(s, 1, P(xp, 1));
                if (xp == P(root, 0)) {
                    W(root, 0, s);
                } else {
                    uint8_t* const p = P(xp, 1);
                    if (xp == P(p, 9)) W(p, 9, s);
                    else W(p, 5, s);
                }
                W(s, 9, xp);
                W(xp, 1, s);
                s = P(xp, 5);
            }
            uint8_t* const sr = P(s, 9);
            uint8_t* sl;
            if ((sr == nullptr || sr[0] == 1) && ((sl = P(s, 5)) == nullptr || sl[0] == 1)) {
                s[0] = 0;                                        // both nephews black: recolour, move up
                x = xp;
                xp = P(xp, 1);
                continue;
            }
            sl = P(s, 5);
            if (sl == nullptr || sl[0] == 1) {                   // near (right) nephew red: rotate left about s
                if (uint8_t* t = P(s, 9)) t[0] = 1;
                uint8_t* const r = P(s, 9);
                s[0] = 0;
                W(s, 9, P(r, 5));
                if (uint8_t* t = P(r, 5)) W(t, 1, s);
                W(r, 1, P(s, 1));
                if (s == P(root, 0)) {
                    W(root, 0, r);
                } else {
                    uint8_t* const p = P(s, 1);
                    if (s == P(p, 5)) W(p, 5, r);
                    else W(p, 9, r);
                }
                W(r, 5, s);
                W(s, 1, r);
                s = P(xp, 5);
            }
            s[0] = xp[0];                                        // far nephew red: rotate right about xp, done
            xp[0] = 1;
            if (uint8_t* t = P(s, 5)) t[0] = 1;
            uint8_t* const s2 = P(xp, 5);
            W(xp, 5, P(s2, 9));
            if (uint8_t* t = P(s2, 9)) W(t, 1, xp);
            W(s2, 1, P(xp, 1));
            if (xp == P(root, 0)) {
                W(root, 0, s2);
            } else {
                uint8_t* const p = P(xp, 1);
                if (xp == P(p, 9)) W(p, 9, s2);
                else W(p, 5, s2);
            }
            W(s2, 9, xp);
            W(xp, 1, s2);
            break;
        }
    }
    if (x != nullptr) x[0] = 1;
    return ret;
}

} // namespace h2::impl
