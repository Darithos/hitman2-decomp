// ZBreath_ClassInfo_init -- 0x0042D130 -- startup function that fills in the static ClassInfo object of the class by calling 0x0042CE60.
//
//   uint32_t __cdecl ZBreath_ClassInfo_init(void);   // plain RET, no arguments; ECX/EDX at entry are ignored (the original overwrites them); EAX = the result of the 0x0042CE60 call
//                                      // (the last instruction that writes EAX before RET: the function is NOT void)
//
//   0x0042CE60 is a __thiscall with this = 0x006A8D1C (the static ClassInfo) and 7 stack dwords (RET 28). C argument order:
//     0x00684B6C, 0x1348, 0x00684B2C, 0x002000EC, 0, 0, 0x0042F1F0
//   Callee EAX (read in decomp/lab/0042CE60.asm): a single straight path, `mov eax,ecx` at its start, one RET 0x1c at the end; EAX = its `this` (full 32 bits).
// Verified in the function lab (tests/lab/ZBreath_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZBreath_ClassInfo_init(void* /*ecx*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x0042CE60, reinterpret_cast<const void*>(0x006A8D1C),
                                  0x00684B6Cu, 0x1348u, 0x00684B2Cu, 0x002000ECu, 0u, 0u, 0x0042F1F0u);
}

} // namespace h2::impl
