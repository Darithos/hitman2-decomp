// FUN_005b93c0 -- 0x005B93C0 -- iozip.cpp: free the pointer of each entry of an array (stride 0xC, first pointer at this+0x18, count at this+0x88) through the global allocator.
//
//   uint32_t __thiscall FUN_005b93c0(void* this);       // plain RET, no stack argument; EAX = the count re-read from this+0x88 (0 when the count is 0), all of EAX
//
//   count = [this+0x88] ; if (count != 0) { i = 0 ; off = 0x18 ; do {
//       p = [this+off] ; if (p != 0) { a = [[0x006643CC]] ;       // 0x006643CC (.rdata) holds the ADDRESS of the allocator global 0x006A8C58
//                                      if (a != 0) a->vf3(p) ;    // call [vt+0xC], one stack argument, ECX = a
//                                      else        0x005A0D12(p) ; }   // CRT free: __cdecl, `push eax ; call ; add esp,4`
//       count = [this+0x88] ;  ++i ;  off += 0xC ;                // count re-read after every round
//   } while (i != count) ; }
//   return count ;
//
// EAX at the ret is the re-read count on every path (the call results are overwritten by `mov eax,[ebx+0x88]`), so no callee-EAX preload is needed.
// Globals: 0x006A8C58 (read, a pointer; declared in the lab test). Verified in the function lab (tests/lab/FUN_005b93c0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_005b93c0(void* self, void* /*edx*/) {
    uint32_t count = h2::rd<uint32_t>(self, 0x88);
    if (count == 0) return 0u;
    uint32_t i = 0;
    uint32_t off = 0x18;
    do {
        const uint32_t p = h2::rd<uint32_t>(self, off);
        if (p != 0) {
            void* const alloc = h2::gp(h2::g<uint32_t>(0x006643CC));
            if (alloc) h2::vcall<uint32_t>(alloc, 3, p);
            else h2::callCdecl<uint32_t>(0x005A0D12, p);
        }
        count = h2::rd<uint32_t>(self, 0x88);
        ++i;
        off += 0xC;
    } while (i != count);
    return count;
}

} // namespace h2::impl
