// FUN_005dd660 -- 0x005DD660 -- scriptengine.cpp: red-black tree insert fix-up. Nodes are packed (pack 1): byte +0 colour (0 = red, 1 = black),
// +1 parent, +5 left, +9 right; rootCell points at the tree's root pointer. The new node x is coloured red, then the usual fix-up: while the
// parent is red, recolour (red uncle: parent and uncle black, grandparent red, continue there) or rotate (black / missing uncle: an inner
// child first rotates at the parent, then the grandparent is rotated the other way); finally the root is coloured black.
// Same tree layout as FUN_005de2c0 (wave sn, the left rotation helper of this tree; here both rotations are inlined by the compiler).
//
//   void __fastcall FUN_005dd660(Node* x /*ECX*/, Node** rootCell /*EDX*/);   // TRUE REGISTER CONVENTION: ECX and EDX are both inputs
//   // (`mov byte ptr [ecx],0 ; cmp ecx,[edx]`), no stack argument, plain RET.
//
// EAX: not a result. The path x == root never writes EAX (the caller's EAX comes back), the other paths leave the root pointer in EAX. A
// function with an EDX input cannot take entryEax, so it is `void`: all six callers (0x005DD502 in FUN_005dd450, 0x005DE4CE in FUN_005de380,
// 0x005E2E1B in FUN_005e2bf0, 0x005E31AE in FUN_005e3060, 0x005E5E12 in FUN_005e5d60, 0x005E63CE in FUN_005e6280) do `inc dword ptr [reg+4]`
// and then `mov eax,[esp+N]` right after the call: none reads EAX.
// Every field is read where (and as often as) the original reads it, in its order; the writes keep the original's order (the test builds
// trees whose nodes alias nothing else, but the order is kept anyway).
// pad 005DD66D(3 bytes, skipped: `lea ecx,[ecx]` before the loop head, not reproduced).
// cov_waiver +0x74..+0x77 and +0x119..+0x11C (`mov [edx],eax ; jmp`, the inner rotation's "parent was the root" store): the inner rotation
// runs only when the parent p is RED, and the root is black whenever this function is entered (every exit of this function colours the root
// black, and a lone root takes the x == root exit), so p is never the root on a well-formed tree.
// cov_waiver +0x85..+0x87 (`mov [esi+9],eax`) and +0x12A..+0x12C (`mov [esi+5],eax`): the inner rotation's "p is the other child of its
// parent" store: p's parent is g and the code has just tested p == L(g) (resp. p == R(g)), with no store to g in between: unreachable on a
// tree whose child / parent links agree. The lab drives every other instruction on random well-formed trees.
// Verified in the function lab (tests/lab/FUN_005dd660.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
inline uint8_t* Fdd660_P(const void* n) { return (uint8_t*)h2::rdp(n, 1); }
inline uint8_t* Fdd660_L(const void* n) { return (uint8_t*)h2::rdp(n, 5); }
inline uint8_t* Fdd660_R(const void* n) { return (uint8_t*)h2::rdp(n, 9); }
} // namespace

void __fastcall FUN_005dd660(void* xIn, void* rootCellIn) {
    uint8_t* x = (uint8_t*)xIn;
    uint8_t* const rootCell = (uint8_t*)rootCellIn;
    h2::wr<uint8_t>(x, 0, 0);
    if (x == (uint8_t*)h2::rdp(rootCell, 0)) {
        h2::wr<uint8_t>(h2::rdp(rootCell, 0), 0, 1);
        return;
    }
    for (;;) {
        uint8_t* p = Fdd660_P(x);
        if (h2::rd<uint8_t>(p, 0) != 0) {
            h2::wr<uint8_t>(h2::rdp(rootCell, 0), 0, 1);
            return;
        }
        uint8_t* const g = Fdd660_P(p);
        uint8_t* u = Fdd660_L(g);
        bool recolour;
        if (p == u) {
            // parent is a left child; the uncle is the grandparent's right child
            u = Fdd660_R(g);
            recolour = u != nullptr && h2::rd<uint8_t>(u, 0) == 0;
            if (!recolour) {
                if (x == Fdd660_R(p)) {                      // inner child: rotate left at the parent
                    uint8_t* const n = p;
                    uint8_t* const y = Fdd660_R(n);
                    h2::wr<uint32_t>(n, 9, h2::rd<uint32_t>(y, 5));
                    if (Fdd660_L(y) != nullptr) h2::wr<uint32_t>(Fdd660_L(y), 1, (uint32_t)(uintptr_t)n);
                    h2::wr<uint32_t>(y, 1, h2::rd<uint32_t>(n, 1));
                    if (n == (uint8_t*)h2::rdp(rootCell, 0)) {
                        h2::wr<uint32_t>(rootCell, 0, (uint32_t)(uintptr_t)y);
                    } else {
                        uint8_t* const pp = Fdd660_P(n);
                        if (n == Fdd660_L(pp)) h2::wr<uint32_t>(pp, 5, (uint32_t)(uintptr_t)y);
                        else h2::wr<uint32_t>(pp, 9, (uint32_t)(uintptr_t)y);
                    }
                    h2::wr<uint32_t>(y, 5, (uint32_t)(uintptr_t)n);
                    h2::wr<uint32_t>(n, 1, (uint32_t)(uintptr_t)y);
                    x = n;
                }
                h2::wr<uint8_t>(Fdd660_P(x), 0, 1);
                h2::wr<uint8_t>(Fdd660_P(Fdd660_P(x)), 0, 0);
                uint8_t* const a = Fdd660_P(Fdd660_P(x));        // rotate right at the grandparent
                uint8_t* const s = Fdd660_L(a);
                h2::wr<uint32_t>(a, 5, h2::rd<uint32_t>(s, 9));
                if (Fdd660_R(s) != nullptr) h2::wr<uint32_t>(Fdd660_R(s), 1, (uint32_t)(uintptr_t)a);
                h2::wr<uint32_t>(s, 1, h2::rd<uint32_t>(a, 1));
                if (a == (uint8_t*)h2::rdp(rootCell, 0)) {
                    h2::wr<uint32_t>(rootCell, 0, (uint32_t)(uintptr_t)s);
                } else {
                    uint8_t* const pa = Fdd660_P(a);
                    if (a == Fdd660_R(pa)) h2::wr<uint32_t>(pa, 9, (uint32_t)(uintptr_t)s);
                    else h2::wr<uint32_t>(pa, 5, (uint32_t)(uintptr_t)s);
                }
                h2::wr<uint32_t>(s, 9, (uint32_t)(uintptr_t)a);
                h2::wr<uint32_t>(a, 1, (uint32_t)(uintptr_t)s);
            }
        } else {
            // parent is a right child; the uncle (already read) is the grandparent's left child
            recolour = u != nullptr && h2::rd<uint8_t>(u, 0) == 0;
            if (!recolour) {
                if (x == Fdd660_L(p)) {                      // inner child: rotate right at the parent
                    uint8_t* const n = p;
                    uint8_t* const y = Fdd660_L(n);
                    h2::wr<uint32_t>(n, 5, h2::rd<uint32_t>(y, 9));
                    if (Fdd660_R(y) != nullptr) h2::wr<uint32_t>(Fdd660_R(y), 1, (uint32_t)(uintptr_t)n);
                    h2::wr<uint32_t>(y, 1, h2::rd<uint32_t>(n, 1));
                    if (n == (uint8_t*)h2::rdp(rootCell, 0)) {
                        h2::wr<uint32_t>(rootCell, 0, (uint32_t)(uintptr_t)y);
                    } else {
                        uint8_t* const pp = Fdd660_P(n);
                        if (n == Fdd660_R(pp)) h2::wr<uint32_t>(pp, 9, (uint32_t)(uintptr_t)y);
                        else h2::wr<uint32_t>(pp, 5, (uint32_t)(uintptr_t)y);
                    }
                    h2::wr<uint32_t>(y, 9, (uint32_t)(uintptr_t)n);
                    h2::wr<uint32_t>(n, 1, (uint32_t)(uintptr_t)y);
                    x = n;
                }
                h2::wr<uint8_t>(Fdd660_P(x), 0, 1);
                h2::wr<uint8_t>(Fdd660_P(Fdd660_P(x)), 0, 0);
                uint8_t* const a = Fdd660_P(Fdd660_P(x));        // rotate left at the grandparent
                uint8_t* const s = Fdd660_R(a);
                h2::wr<uint32_t>(a, 9, h2::rd<uint32_t>(s, 5));
                if (Fdd660_L(s) != nullptr) h2::wr<uint32_t>(Fdd660_L(s), 1, (uint32_t)(uintptr_t)a);
                h2::wr<uint32_t>(s, 1, h2::rd<uint32_t>(a, 1));
                if (a == (uint8_t*)h2::rdp(rootCell, 0)) {
                    h2::wr<uint32_t>(rootCell, 0, (uint32_t)(uintptr_t)s);
                } else {
                    uint8_t* const pa = Fdd660_P(a);
                    if (a == Fdd660_L(pa)) h2::wr<uint32_t>(pa, 5, (uint32_t)(uintptr_t)s);
                    else h2::wr<uint32_t>(pa, 9, (uint32_t)(uintptr_t)s);
                }
                h2::wr<uint32_t>(s, 5, (uint32_t)(uintptr_t)a);
                h2::wr<uint32_t>(a, 1, (uint32_t)(uintptr_t)s);
            }
        }
        if (recolour) {
            h2::wr<uint8_t>(p, 0, 1);
            h2::wr<uint8_t>(u, 0, 1);
            h2::wr<uint8_t>(Fdd660_P(Fdd660_P(x)), 0, 0);
            x = Fdd660_P(Fdd660_P(x));
        }
        uint8_t* const r = (uint8_t*)h2::rdp(rootCell, 0);
        if (x == r) {
            h2::wr<uint8_t>(r, 0, 1);
            return;
        }
    }
}

} // namespace h2::impl
