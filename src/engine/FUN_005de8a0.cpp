// FUN_005de8a0 -- 0x005DE8A0 -- destructor body of an OpaqueType_t-family object (callers: SEH unwind funclets 0x00638BD3 / 0x00638BF3, 0x005DCB6D, 0x005DCE23): reset the vtable to 0x00661208 and
// destroy + free the owned sub-object at this+4.
//
//   uint32_t __thiscall FUN_005de8a0(void* this);          // plain RET, no stack argument; EAX = entry EAX when this+4 is null, else the free's EAX
//
//   p = this->[+4] ;  this->vtable = 0x00661208 ;           // the pointer is read BEFORE the vtable store, the null test is on that read
//   if (p == 0) return entryEax ;                          // `jz` skips both calls: EAX is never written (TEST does not touch it)
//   0x005DE8C0(p) ;                                        // __thiscall, plain RET (185 bytes: the sub-object's destructor body), result ignored
//   return 0x005F4400(p) ;                                 // __cdecl (`add esp,4` after it): the script VM's free; EAX = its result (it writes EAX first thing: `mov eax,[0x6643CC]`)
//
// Verified in the function lab (tests/lab/FUN_005de8a0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005de8a0(void* self, uint32_t entryEax) {
    void* const p = h2::rdp(self, 4);
    h2::wr<uint32_t>(self, 0, 0x00661208u);
    if (p == nullptr) return entryEax;
    h2::callThis<uint32_t>(0x005DE8C0, p);
    return h2::callCdecl<uint32_t>(0x005F4400, p);
}

} // namespace h2::impl
