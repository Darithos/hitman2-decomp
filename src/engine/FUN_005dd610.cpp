// FUN_005dd610 -- 0x005DD610 -- scriptengine.cpp: step a tree iterator to the previous node (in-order predecessor; nodes keep colour at +0, parent +1, left child +5, right +9;
// [iterator] is the current node pointer; the header node is recognised by colour 0 and grandparent == itself).
//
//   uint32_t __thiscall FUN_005dd610(void* it);       // plain RET, no stack argument; EAX = the last value loaded into EAX (below)
//
//   n = [it];
//   if (byte[n] == 0 && [[n+1]+1] == n) { [it] = [n+9] ; return [n+1] ; }       // header special case: jump to the right child; EAX = the parent
//   l = [n+5];
//   if (l != 0) { r = [l+9] ; while (r != 0) { l = r ; r = [l+9] ; } [it] = l ; return 0 ; }   // left child, then all the way right; EAX = the final 0 (`test eax,eax ; jz`)
//   p = [n+1];                                                                    // no left child: climb while we are the left child of the parent
//   if (n == [p+5]) do { [it] = p ; p = [p+1] ; } while ([it] == [p+5]) ;
//   [it] = p ; return p ;
//
// pad 005DD64A (6 bytes `lea ebx,[ebx]`, executed on the fall-through into the climbing loop, skipped by the jump out).
// Verified in the function lab (tests/lab/FUN_005dd610.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall FUN_005dd610(void* it, void* /*edx*/) {
    void* n = rdp(it, 0);
    if (rd<uint8_t>(n, 0) == 0) {
        void* p0 = rdp(n, 1);
        if (rdp(p0, 1) == n) {
            wr<uint32_t>(it, 0, rd<uint32_t>(n, 9));
            return (uint32_t)(uintptr_t)p0;
        }
    }
    void* l = rdp(n, 5);
    if (l != nullptr) {
        void* r = rdp(l, 9);
        while (r != nullptr) {
            l = r;
            r = rdp(l, 9);
        }
        wr<uint32_t>(it, 0, (uint32_t)(uintptr_t)l);
        return 0u;
    }
    void* p = rdp(n, 1);
    if (n == rdp(p, 5)) {
        for (;;) {
            wr<uint32_t>(it, 0, (uint32_t)(uintptr_t)p);
            p = rdp(p, 1);
            if (rdp(it, 0) != rdp(p, 5)) break;
        }
    }
    wr<uint32_t>(it, 0, (uint32_t)(uintptr_t)p);
    return (uint32_t)(uintptr_t)p;
}

} // namespace h2::impl
