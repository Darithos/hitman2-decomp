// FUN_00460590 -- 0x00460590 -- ZAllocMany record reader (called by ZAllocMany_vf173 0x004606F4 and ZAllocMany_vf202 0x004605C9): read three typed values from a variant stream and store them:
// `this.f[+0x72] = s.float()`, `this.w[+0x76] = s.word()`, `this.i[+0x78] = s.int()`; returns the last value.   (x87)
//
//   uint32_t __thiscall FUN_00460590(void* this, void* stream);   // RET 4; EAX = the result of 0x005C1430 (all of EAX, see below)
//
//   a = 0x005C1240(stream)      // __thiscall, no stack argument, plain RET: the value comes back in ST0 (FLD float / FLD double / FILD qword / constant 0.0 for an unknown tag)
//   this.f[+0x72] = a           // fstp dword [esi+0x72]  (ONE rounding from the live ST0 to float: the callee is typed `float`, so the compiler emits call + fstp dword and no double detour)
//   b = 0x005C1530(stream)      // __thiscall, plain RET: the value comes back in AX (every path ends `mov ax,dx`; EAX bits 16..31 are the caller's, and are not used here)
//   this.w[+0x76] = (uint16_t)b // mov word [esi+0x76],ax   (done BEFORE the third call)
//   c = 0x005C1430(stream)      // __thiscall, plain RET: every path ends `mov eax,edx`, so EAX is written in full
//   this.i[+0x78] = c ; return c
//
// ECX = stream at all three calls (`mov ecx,edi`; edi = [esp+0xc] = the stack argument). 0x005C1240 / 0x005C1530 / 0x005C1430 read and advance the stream cursor [stream+0] (the lab mocks them).
// Verified in the function lab (tests/lab/FUN_00460590.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00460590(void* self, void* /*edx*/, void* stream) {
    h2::wr<float>(self, 0x72, h2::callThis<float>(0x005C1240, stream));
    const uint32_t b = h2::callThis<uint32_t>(0x005C1530, stream);
    h2::wr<uint16_t>(self, 0x76, static_cast<uint16_t>(b));
    const uint32_t c = h2::callThis<uint32_t>(0x005C1430, stream);
    h2::wr<uint32_t>(self, 0x78, c);
    return c;
}

} // namespace h2::impl
