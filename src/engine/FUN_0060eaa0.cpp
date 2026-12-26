// FUN_0060eaa0 -- 0x0060EAA0 -- size check helper: returns 0x34 when [this+0xC] is 0 and the size argument (EDX) is 0x1C; otherwise stores vtable 0x0060EA90 into this and returns -1.
//
//   uint32_t __fastcall FUN_0060eaa0(void* this /*ECX*/, uint32_t size /*EDX*/);      // TRUE REGISTER CONVENTION: ECX and EDX are inputs (callers 0x0060D8B9, 0x0060D94C ... : `mov edx,edi ; mov ecx,esi ; call`,
//                                                                                    //   then `pop edi ; pop esi ; ret 0xC` = the result is returned), plain RET, no stack argument
//   if ([this+0xC] == 0 && size == 0x1C) return 0x34;
//   [this] = 0x0060EA90 ;  return 0xFFFFFFFF ;            // `or eax,-1`
// EAX AT THE RET: all of EAX (0x34, or -1 on the store path; `mov eax,[ecx+0xC]` is overwritten on both paths).
// Verified in the function lab (tests/lab/FUN_0060eaa0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_0060eaa0(void* self, uint32_t size) {
    if (h2::rd<uint32_t>(self, 0xC) == 0u && size == 0x1Cu) return 0x34u;
    h2::wr<uint32_t>(self, 0, 0x0060EA90u);
    return 0xFFFFFFFFu;
}

} // namespace h2::impl
