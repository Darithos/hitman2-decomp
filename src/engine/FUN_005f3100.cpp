// FUN_005f3100 -- 0x005F3100 -- six-argument interface method (data ref 0x00661E1C, the slot before the vtable 0x00661E24): allocate `size` bytes, hand the block and the size back through
// two out-pointers, clear two more out-values, return 1 in AL.
//
//   uint32_t __stdcall-shaped FUN_005f3100(<ECX/EDX not read>, a1, uint32_t size, uint32_t* pBlock, uint32_t* pSize, uint32_t* pOut1, uint32_t* pOut2);   // RET 0x18; vtable data ref only,
//                                                                                                 // no direct caller: convention read from the asm (ECX is first written at 0x005F310B)
//
//   r = 0x005D4FD0(size);                // __cdecl, one stack argument, plain RET, `push esi ; call ; add esp,4` (ECX not read); an allocation: a1 (the first stack argument) is never read
//   *pBlock = r ; *pSize = size ; *pOut1 = 0 ; *pOut2 = 0 ;       // in this order (the pointers may alias)
//   return (pOut1 & 0xFFFFFF00) | 1;      // EAX = the third pointer argument loaded by `mov eax,[esp+0x1c]`, then `mov al,1`: only AL is written
//
// EAX AT THE RET: `mov eax,[esp+0x1c]` (pOut1) is the last full write, then AL = 1: EAX = (pOut1 & 0xFFFFFF00) | 1.
// Verified in the function lab (tests/lab/FUN_005f3100.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005f3100(void* /*ecx*/, void* /*edx*/, uint32_t /*a1*/, uint32_t size, uint32_t* pBlock, uint32_t* pSize, uint32_t* pOut1, uint32_t* pOut2) {
    const uint32_t r = h2::callCdecl<uint32_t>(0x005D4FD0, size);
    *pBlock = r;
    *pSize = size;
    *pOut1 = 0u;
    *pOut2 = 0u;
    return ((uint32_t)(uintptr_t)pOut1 & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
