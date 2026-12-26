// FUN_005ccc00 -- 0x005CCC00 -- zrunmatposanim.cpp (an inlined std::_Tree of the MSVC 6 STL): the colour fix-up after an erase in a red-black tree. The tree
// object holds the root at +4 and the nil sentinel at +8; a node is [+0] parent, [+4] left, [+8] right, byte +0x10 colour (0 / 1 as the tree uses them). While
// x is not the root and its colour byte is 0, the classic four cases run with x on the left (sibling = parent->right) or mirrored on the right: sibling colour 1
// -> recolour + rotate the parent; both sibling children 0 -> sibling = 1 and x = parent; else (an inner rotation of the sibling when its far child is 0) copy
// the parent's colour to the sibling, clear the parent and the far child, rotate the parent and end with x = root. Finally x's colour = 0.
// Every pointer is re-read from memory exactly where the original re-reads it (the nodes may alias in a damaged tree).
//
//   uint32_t __thiscall FUN_005ccc00(void* tree, void* x);   // RET 4
//
// EAX AT THE RET: the caller's EAX when x is the root or x's colour is non-zero at the start (`entryEax`: EAX is never written on those paths); otherwise the
// last node pointer the original loaded into EAX (tracked as `eax` below).
// Plain C++ (the loop is a loop); no calls.
// Verified in the function lab (tests/lab/FUN_005ccc00.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005ccc00(void* self, uint32_t entryEax, void* xArg) {
    uint8_t* const t = static_cast<uint8_t*>(self);
    uint8_t* x = static_cast<uint8_t*>(xArg);
    uint32_t eax = entryEax;
    auto P = [](uint8_t* n, int off) { return static_cast<uint8_t*>(h2::rdp(n, off)); };
    auto C = [](uint8_t* n) { return h2::rd<uint8_t>(n, 0x10); };
    auto SC = [](uint8_t* n, uint8_t v) { h2::wr<uint8_t>(n, 0x10, v); };
    auto W = [](uint8_t* n, int off, uint8_t* v) { h2::wr<uint32_t>(n, off, (uint32_t)(uintptr_t)v); };
    if (x == P(t, 4)) {
        SC(x, 0);
        return eax;
    }
    do {
        if (C(x) != 0) break;
        uint8_t* esi = P(x, 0);
        uint8_t* a = P(esi, 4);
        eax = (uint32_t)(uintptr_t)a;
        if (x == a) {
            // x is the left child: sibling a = parent->right
            a = P(esi, 8);
            eax = (uint32_t)(uintptr_t)a;
            if (C(a) == 1) {
                SC(a, 0);
                SC(P(x, 0), 1);
                a = P(x, 0);
                eax = (uint32_t)(uintptr_t)a;
                uint8_t* c = P(a, 8);                       // rotate left around a = parent
                W(a, 8, P(c, 4));
                if (P(c, 4) != P(t, 8)) W(P(c, 4), 0, a);
                W(c, 0, P(a, 0));
                esi = P(a, 0);
                if (esi == P(t, 8)) W(t, 4, c);
                else if (a == P(esi, 4)) W(esi, 4, c);
                else W(esi, 8, c);
                W(c, 4, a);
                W(a, 0, c);
                esi = P(x, 0);
                a = P(esi, 8);
                eax = (uint32_t)(uintptr_t)a;
            }
            uint8_t* c = P(a, 4);
            if (C(c) == 0 && C(P(a, 8)) == 0) {
                SC(a, 1);
                x = P(x, 0);
                continue;
            }
            if (C(P(a, 8)) == 0) {
                SC(c, 0);                                   // rotate right around the sibling
                c = P(a, 4);
                SC(a, 1);
                W(a, 4, P(c, 8));
                if (P(c, 8) != P(t, 8)) W(P(c, 8), 0, a);
                W(c, 0, P(a, 0));
                esi = P(a, 0);
                if (esi == P(t, 8)) W(t, 4, c);
                else if (a == P(esi, 8)) W(esi, 8, c);
                else W(esi, 4, c);
                W(c, 8, a);
                W(a, 0, c);
                esi = P(x, 0);
                a = P(esi, 8);
                eax = (uint32_t)(uintptr_t)a;
            }
            SC(a, C(esi));
            SC(P(x, 0), 0);
            a = P(a, 8);
            eax = (uint32_t)(uintptr_t)a;
            SC(a, 0);
            uint8_t* d = P(x, 0);                           // rotate left around the parent
            x = d;
            a = P(d, 8);
            eax = (uint32_t)(uintptr_t)a;
            W(d, 8, P(a, 4));
            if (P(a, 4) != P(t, 8)) W(P(a, 4), 0, d);
            W(a, 0, P(d, 0));
            c = P(d, 0);
            if (c == P(t, 8)) W(t, 4, a);
            else if (d == P(c, 4)) W(c, 4, a);
            else W(c, 8, a);
            W(a, 4, d);
            W(d, 0, a);
            x = P(t, 4);
        } else {
            // x is the right child: sibling a = parent->left (mirror image)
            if (C(a) == 1) {
                SC(a, 0);
                SC(P(x, 0), 1);
                a = P(x, 0);
                eax = (uint32_t)(uintptr_t)a;
                uint8_t* c = P(a, 4);                       // rotate right around a = parent
                W(a, 4, P(c, 8));
                if (P(c, 8) != P(t, 8)) W(P(c, 8), 0, a);
                W(c, 0, P(a, 0));
                esi = P(a, 0);
                if (esi == P(t, 8)) W(t, 4, c);
                else if (a == P(esi, 8)) W(esi, 8, c);
                else W(esi, 4, c);
                W(c, 8, a);
                W(a, 0, c);
                esi = P(x, 0);
                a = P(esi, 4);
                eax = (uint32_t)(uintptr_t)a;
            }
            uint8_t* c = P(a, 8);
            if (C(c) == 0 && C(P(a, 4)) == 0) {
                SC(a, 1);
                x = P(x, 0);
                continue;
            }
            if (C(P(a, 4)) == 0) {
                SC(c, 0);                                   // rotate left around the sibling
                c = P(a, 8);
                SC(a, 1);
                W(a, 8, P(c, 4));
                if (P(c, 4) != P(t, 8)) W(P(c, 4), 0, a);
                W(c, 0, P(a, 0));
                esi = P(a, 0);
                if (esi == P(t, 8)) W(t, 4, c);
                else if (a == P(esi, 4)) W(esi, 4, c);
                else W(esi, 8, c);
                W(c, 4, a);
                W(a, 0, c);
                esi = P(x, 0);
                a = P(esi, 4);
                eax = (uint32_t)(uintptr_t)a;
            }
            SC(a, C(esi));
            SC(P(x, 0), 0);
            a = P(a, 4);
            eax = (uint32_t)(uintptr_t)a;
            SC(a, 0);
            uint8_t* d = P(x, 0);                           // rotate right around the parent
            x = d;
            a = P(d, 4);
            eax = (uint32_t)(uintptr_t)a;
            W(d, 4, P(a, 8));
            if (P(a, 8) != P(t, 8)) W(P(a, 8), 0, d);
            W(a, 0, P(d, 0));
            c = P(d, 0);
            if (c == P(t, 8)) W(t, 4, a);
            else if (d == P(c, 8)) W(c, 8, a);
            else W(c, 4, a);
            W(a, 8, d);
            W(d, 0, a);
            x = P(t, 4);
        }
    } while (x != P(t, 4));
    SC(x, 0);
    return eax;
}

} // namespace h2::impl
