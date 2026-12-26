// FUN_005de310 -- 0x005DE310 -- scriptengine.cpp: tree rotation (right rotation) of node x about its left child y; nodes keep colour at +0, parent +1, left +5, right +9; EDX points at the cell holding the
// root pointer.
//
//   void* __fastcall FUN_005de310(void* x /*ECX*/, void* rootCell /*EDX*/);       // TRUE REGISTER CONVENTION (ECX and EDX are both inputs, `cmp ecx,[edx]`), no stack argument, plain RET
//                                                                          // (callers 0x005DE120 / 0x005E2EC0 / 0x005E60E0 load both registers); EAX = y (the pivot) on every path
//
//   y = [x+5] ;  [x+5] = [y+9] ;  s = [y+9] ;  if (s != 0) [s+1] = x ;  [y+1] = [x+1] ;
//   if (x == [rootCell]) { [rootCell] = y ; [y+9] = x ; [x+1] = y ; return y ; }
//   p = [x+1] ;
//   if (x == [p+9]) [p+9] = y ; else [p+5] = y ;
//   [y+9] = x ;  [x+1] = y ;  return y ;
//
// ESI is saved and restored by the original (push/pop). Every memory access keeps the original's order (re-read of [y+..] after the first store is deliberate: the fields may alias).
// Verified in the function lab (tests/lab/FUN_005de310.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall FUN_005de310(void* x, void* rootCell) {
    void* y = rdp(x, 5);
    wr<uint32_t>(x, 5, rd<uint32_t>(y, 9));
    void* s = rdp(y, 9);
    if (s != nullptr) wr<uint32_t>(s, 1, (uint32_t)(uintptr_t)x);
    wr<uint32_t>(y, 1, rd<uint32_t>(x, 1));
    if (x == rdp(rootCell, 0)) {
        wr<uint32_t>(rootCell, 0, (uint32_t)(uintptr_t)y);
        wr<uint32_t>(y, 9, (uint32_t)(uintptr_t)x);
        wr<uint32_t>(x, 1, (uint32_t)(uintptr_t)y);
        return y;
    }
    void* p = rdp(x, 1);
    if (x == rdp(p, 9)) {
        wr<uint32_t>(p, 9, (uint32_t)(uintptr_t)y);
        wr<uint32_t>(y, 9, (uint32_t)(uintptr_t)x);
        wr<uint32_t>(x, 1, (uint32_t)(uintptr_t)y);
        return y;
    }
    wr<uint32_t>(p, 5, (uint32_t)(uintptr_t)y);
    wr<uint32_t>(y, 9, (uint32_t)(uintptr_t)x);
    wr<uint32_t>(x, 1, (uint32_t)(uintptr_t)y);
    return y;
}

} // namespace h2::impl
