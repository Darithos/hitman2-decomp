// FUN_005b30f0 -- 0x005B30F0 -- operator new(size) with the size in ECX (a register convention: callers do `or ecx,-1 ; scasb ; not ecx ; call`, no stack argument): allocate through the global
// allocator object, or the CRT malloc when there is none. Callers: FUN_005b2da0, FUN_005b2710, FUN_005b2550, FUN_005b5ad0, FUN_005b6fb0 (`mov [..],eax` afterwards).
//
//   uint32_t __fastcall FUN_005b30f0(uint32_t size /*ECX*/);     // plain RET, no stack argument; EAX = the allocation result
//
//   a = [[0x006643CC]];                                // 0x006643CC (.rdata) holds the ADDRESS of the allocator global 0x006A8C58
//   if (a != 0) return a->vf1(size);                   // `mov edx,[eax] ; push ecx ; mov ecx,eax ; call [edx+4] ; ret`: ECX = a, one stack argument (target 0x0041B630: RET 4)
//   return 0x005A0D7B(size & 0x1FFFFFFF);              // CRT malloc: __cdecl (`push ecx ; call ; add esp,4`); the size is masked on this path only
//
// EAX AT THE RET: the callee's result. The allocator slot 1 target (0x0041B630) ends in `mov eax,edi` and the CRT path (_malloc -> __nh_malloc) writes EAX on every path, so the entry EAX
// never reaches the result and no preload is needed.
// Globals: 0x006A8C58 (read, a pointer; declared in the lab test as a pointer global). Verified in the function lab (tests/lab/FUN_005b30f0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005b30f0(uint32_t size, uint32_t /*edx*/) {
    void* const alloc = h2::gp(h2::g<uint32_t>(0x006643CC));
    if (alloc != nullptr) return h2::vcall<uint32_t>(alloc, 1, size);
    return h2::callCdecl<uint32_t>(0x005A0D7B, size & 0x1FFFFFFFu);
}

} // namespace h2::impl
