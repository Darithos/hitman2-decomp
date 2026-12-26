// ZBaseGeom::CalcTotalName -- 0x005BDE90 -- build the full name of a geometry object into the string object `pName`: ask the owner object [this+0x54] to do it, or store the empty name when there is no owner.
//
//   void* __thiscall ZBaseGeom_CalcTotalName(void* this, void* pName, uint32_t arg);       // RET 8 (callers 0x005BB42E ... : `push 1 ; lea eax,[...] ; push eax ; call`); EAX = pName on both paths
//
//   owner = [this+0x54];                               // ECX
//   if (owner) owner->vf113(pName, arg);               // call [vt+0x1C4], TWO stack arguments (the ZGEOM-family target 0x0043C550 ends in RET 8); ECX = owner; its result is ignored
//   else       0x005B2980(pName, 0x00684A94);          // string assign: __thiscall, ECX = pName, one stack argument (the .rdata literal; RET 4)
//   return pName;                                      // `mov eax,esi` on both paths (ESI = the first argument)
//
// The original also pushes ECX as a 4-byte local and zeroes it (`mov [esp+4],0`) before the test: a dead local, never read or passed on, so it has no counterpart here.
// Vtable slot 113 of the owner (a ZGEOM-family object: data/vtables_raw.json lists 0x0043C550 for all 114 classes that have the slot). Verified in the function lab
// (tests/lab/ZBaseGeom_CalcTotalName.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall ZBaseGeom_CalcTotalName(void* self, void* /*edx*/, void* pName, uint32_t arg) {
    void* const owner = h2::rdp(self, 0x54);
    if (owner) {
        h2::vcall<uint32_t>(owner, 113, pName, arg);
    } else {
        h2::callThis<uint32_t>(0x005B2980, pName, 0x00684A94u);
    }
    return pName;
}

} // namespace h2::impl
