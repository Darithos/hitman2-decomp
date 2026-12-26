// ZCAMERA_HM2LookAroundCamera_ClassInfo_init -- 0x004ED5C0 -- startup function that fills in the static ClassInfo object of the class by calling 0x00447B50.
//
//   uint32_t __cdecl ZCAMERA_HM2LookAroundCamera_ClassInfo_init(void);   // plain RET, no arguments; ECX/EDX at entry are ignored (the original overwrites them); EAX = the result of the 0x00447B50 call
//                                      // (the last instruction that writes EAX before RET: the function is NOT void)
//
//   0x00447B50 is a __thiscall with this = 0x006AEE78 (the static ClassInfo) and 13 stack dwords (RET 52). Stack layout, lowest address first (= C argument order):
//     0x0068C0AC, 0x228, 0, 0x0068C0C8, 0x006845D0, 0x3E9, 0x37, 0x00447B40, 0, 0, 0, 0, 0x004EEB00
//   dwords 8..11 are the 16-byte record the original builds on its stack ({0x00447B40,0,0,0}: EDI = ESP, [EDI]=EAX=0x447B40, [+4]=[+8]=[+0xC]=0) and passes by value;
//   all four are written before the call, so the record is reproduced as four explicit dwords. ESI/EDI are saved and restored by the original (callee-saved: nothing for the
//   caller to see).
//   Callee EAX (read in decomp/lab/00447B50.asm): the function is a single straight path, `mov eax,ecx` at its first lines, RET 0x34 at the end; EAX = its `this` on every path
//   (full 32 bits, nothing overwrites it), so a plain callThis result is the exact EAX the original leaves (POP EDI/POP ESI do not touch EAX).
// Verified in the function lab (tests/lab/ZCAMERA_HM2LookAroundCamera_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZCAMERA_HM2LookAroundCamera_ClassInfo_init(void* /*ecx*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x00447B50, reinterpret_cast<const void*>(0x006AEE78),
                                  0x0068C0ACu, 0x228u, 0u, 0x0068C0C8u, 0x006845D0u, 0x3E9u, 0x37u, 0x00447B40u, 0u, 0u, 0u, 0u, 0x004EEB00u);
}

} // namespace h2::impl
