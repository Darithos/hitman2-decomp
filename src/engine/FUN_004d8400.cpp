// FUN_004d8400 -- 0x004D8400 -- slot 32 of the vtable 0x006538B0 (sniper.cpp; the constructor 0x004D8220 stores it into [this]; only a data reference at 0x00653930): Init(a1, stream). Read four values from the stream a2 with
// 0x005C1630 into [this+0x76], [this+0x7A], [this+0x7E], [this+0x82] (ODD offsets: packed class). a1 is ignored.
//
//   uint32_t __thiscall FUN_004d8400(void* this, uint32_t a1, void* stream);   // RET 8; EAX = the fourth 0x005C1630 call's result
//
//   [this+0x76] = 0x005C1630(stream);  [this+0x7A] = ...(stream);  [this+0x7E] = ...(stream);  [this+0x82] = ...(stream);
//   return the last result;
//
// 0x005C1630: __thiscall, ECX = stream (the stream cursor object), no stack argument, plain RET (134 bytes); it writes ALL of EAX on every path (`mov eax,ebx` before each of its four
// `ret`s), so the entry EAX of the first call (the caller's) cannot leak, and the result of the last call is the function's EAX in full. Each result is stored right after its call.
// Convention from the asm (`mov esi,ecx`, `mov edi,[esp+0x10]` = the SECOND stack argument after two pushes, `ret 8`). Only a data reference (0x00653930), no direct caller.
// Verified in the function lab (tests/lab/FUN_004d8400.cpp), the callee mocked. Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_004d8400(void* self, void* /*edx*/, uint32_t /*a1*/, void* stream) {
    h2::wr<uint32_t>(self, 0x76, h2::callThis<uint32_t>(0x005C1630, stream));
    h2::wr<uint32_t>(self, 0x7A, h2::callThis<uint32_t>(0x005C1630, stream));
    h2::wr<uint32_t>(self, 0x7E, h2::callThis<uint32_t>(0x005C1630, stream));
    const uint32_t last = h2::callThis<uint32_t>(0x005C1630, stream);
    h2::wr<uint32_t>(self, 0x82, last);
    return last;
}

} // namespace h2::impl
