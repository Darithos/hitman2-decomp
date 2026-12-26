// FUN_005b6ed0 -- 0x005B6ED0 -- close the stdio handle held in the first field of an object, then free the object; returns the close result.
//
//   uint32_t __stdcall FUN_005b6ed0(void* a1);          // RET 4; ECX is never read (the first access to it is `mov ecx,[0x006643CC]`), so the lab/hook form is
//                                                       //   __fastcall(void* /*ecx*/, void* /*edx*/, a1). Only a vtable data reference (0x0065F514), no direct caller.
//
//   r = 0x005A1A7E(*(uint32_t*)a1);                     // CRT fclose-like: __cdecl, `push eax ; call ; add esp,4`, writes all of EAX on every path (mov eax,edi / or eax,-1)
//   a = [[0x006643CC]];                                 // 0x006643CC (.rdata) holds the ADDRESS of the allocator global 0x006A8C58; the original reads the global once, AFTER the close call
//   if (a != 0) a->vf3(a1);                             // call [vt+0xC], one stack argument (the slot pops it), ECX = a: operator_delete inlined (same code as 0x005F4400)
//   else        0x005A0D12(a1);                         // CRT free: __cdecl, `push esi ; call ; add esp,4`
//   return r;                                           // `mov eax,edi` on both paths: all of EAX is the close result
//
// Globals: 0x006A8C58 (read, a pointer; declared in the lab test as a pointer global). Verified in the function lab (tests/lab/FUN_005b6ed0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_005b6ed0(void* /*ecx*/, void* /*edx*/, void* a1) {
    const uint32_t r = h2::callCdecl<uint32_t>(0x005A1A7E, h2::rd<uint32_t>(a1, 0));
    void* const alloc = h2::gp(h2::g<uint32_t>(0x006643CC));
    if (alloc) h2::vcall<uint32_t>(alloc, 3, a1);
    else h2::callCdecl<uint32_t>(0x005A0D12, a1);
    return r;
}

} // namespace h2::impl
