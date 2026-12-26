// FUN_005de2c0 -- 0x005DE2C0 -- scriptengine.cpp: tree rotation (left rotation) of node x about its right child y; nodes keep colour at +0, parent +1, left +5, right +9; EDX points at the cell holding the
// root pointer.
//
//   void* __fastcall FUN_005de2c0(void* x /*ECX*/, void* rootCell /*EDX*/);       // TRUE REGISTER CONVENTION (ECX and EDX are both inputs, `cmp ecx,[edx]`), no stack argument, plain RET
//                                                                          // (callers 0x005DE120 / 0x005E2EC0 / 0x005E60E0 load both registers); EAX = y (the pivot) on every path
//
//   y = [x+9] ;  [x+9] = [y+5] ;  s = [y+5] ;  if (s != 0) [s+1] = x ;  [y+1] = [x+1] ;
//   if (x == [rootCell]) { [rootCell] = y ; [y+5] = x ; [x+1] = y ; return y ; }
//   p = [x+1] ;
//   if (x == [p+5]) [p+5] = y ; else [p+9] = y ;
//   [y+5] = x ;  [x+1] = y ;  return y ;
//
// ESI is saved and restored by the original (push/pop). Every memory access keeps the original's order (re-read of [y+..] after the first store is deliberate: the fields may alias).
// Verified in the function lab (tests/lab/FUN_005de2c0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall FUN_005de2c0(void* x, void* rootCell) {
    void* y = rdp(x, 9);
    wr<uint32_t>(x, 9, rd<uint32_t>(y, 5));
    void* s = rdp(y, 5);
    if (s != nullptr) wr<uint32_t>(s, 1, (uint32_t)(uintptr_t)x);
    wr<uint32_t>(y, 1, rd<uint32_t>(x, 1));
    if (x == rdp(rootCell, 0)) {
        wr<uint32_t>(rootCell, 0, (uint32_t)(uintptr_t)y);
        wr<uint32_t>(y, 5, (uint32_t)(uintptr_t)x);
        wr<uint32_t>(x, 1, (uint32_t)(uintptr_t)y);
        return y;
    }
    void* p = rdp(x, 1);
    if (x == rdp(p, 5)) {
        wr<uint32_t>(p, 5, (uint32_t)(uintptr_t)y);
        wr<uint32_t>(y, 5, (uint32_t)(uintptr_t)x);
        wr<uint32_t>(x, 1, (uint32_t)(uintptr_t)y);
        return y;
    }
    wr<uint32_t>(p, 9, (uint32_t)(uintptr_t)y);
    wr<uint32_t>(y, 5, (uint32_t)(uintptr_t)x);
    wr<uint32_t>(x, 1, (uint32_t)(uintptr_t)y);
    return y;
}

} // namespace h2::impl
