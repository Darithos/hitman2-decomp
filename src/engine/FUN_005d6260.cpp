// FUN_005d6260 -- 0x005D6260 -- SDL script engine string/array release: free the buffer [this+0] when it is non-empty (called by the destructors of the sub-objects, e.g. FUN_005ddb40).
//
//   uint32_t __thiscall FUN_005d6260(void* this);        // plain RET, no stack argument (callers: `lea ecx,[esi+0x38]; call`, EAX unused by them)
//
//   begin = [this] ;  size = [this+8] - begin ;
//   if (begin == 0 || size == 0) return size ;           // EAX = size (the `sub eax,edx`; `test` does not change it): ALL of EAX
//   return 0x005C93B0(begin, size) ;                     // __stdcall, RET 8, ECX NOT read (it overwrites ECX first); EAX = the callee's result (the allocator's free, a virtual call or 0x005A0D12):
//                                                        //   it writes EAX on every path (`mov eax,[0x6643CC]` first), so nothing of the caller's EAX can leak
//
// Verified in the function lab (tests/lab/FUN_005d6260.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005d6260(void* self, void* /*edx*/) {
    const uint32_t begin = h2::rd<uint32_t>(self, 0);          // mov edx,[ecx]
    const uint32_t size = h2::rd<uint32_t>(self, 8) - begin;   // mov eax,[ecx+8] ; sub eax,edx
    if (begin == 0u || size == 0u) return size;
    return h2::callStd<uint32_t>(0x005C93B0, begin, size);     // push eax(size) ; push edx(begin) ; call
}

} // namespace h2::impl
