// FUN_005c1750 -- 0x005C1750 -- dbread.cpp: scalar deleting destructor: store the vtable 0x0065F618, free the buffer pointer at this+4 and, when bit 0 of the flag argument is set, free the object.
//
//   void* __thiscall FUN_005c1750(void* this, uint32_t flags);       // RET 4; EAX = this (`mov eax,esi` on every path, all of EAX)
//
//   p = [this+4] ; [this] = 0x0065F618 ;
//   free(p) ;                                          // inlined operator_delete: a = [[0x006643CC]] (-> allocator global 0x006A8C58, read once per free);
//                                                      //   a != 0: a->vf3(p) (call [vt+0xC], one stack argument, ECX = a)   else 0x005A0D12(p) (CRT free, __cdecl, add esp,4)
//   if (flags & 1) free(this) ;                        // same inlined code, the global is read again
//   return this ;
//
// Globals: 0x006A8C58 (read, a pointer; declared in the lab test). Verified in the function lab (tests/lab/FUN_005c1750.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
inline void C1750_Free(uint32_t p) {
    void* const alloc = h2::gp(h2::g<uint32_t>(0x006643CC));
    if (alloc) h2::vcall<uint32_t>(alloc, 3, p);
    else h2::callCdecl<uint32_t>(0x005A0D12, p);
}
} // namespace

void* __fastcall FUN_005c1750(void* self, void* /*edx*/, uint32_t flags) {
    const uint32_t p = h2::rd<uint32_t>(self, 4);
    h2::wr<uint32_t>(self, 0, 0x0065F618u);
    C1750_Free(p);
    if (flags & 1u) C1750_Free((uint32_t)(uintptr_t)self);
    return self;
}

} // namespace h2::impl
