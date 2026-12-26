// ZPlayer vtable slot 362 -- 0x0045D7F0 -- when vf191(0) says yes: copy the 3x3 matrix at this+0x24 to the first argument and the vector at this+0x48 to the second.
//
//   uint32_t __thiscall ZPlayer_vf362(ZPlayer* this, void* matrixOut, void* vecOut);     // RET 8; EAX: see below
//
// r = this.vf191(0);  if ((r & 0xFF) == 0) return r;                          // EAX at that ret is the callee's FULL EAX (AL = 0)
// 0x005C2080(ECX = matrixOut, EDX = this+0x24)                                // not a plain __thiscall: ECX = destination, EDX = source, no stack args, plain RET. It is
//                                                                             //   `push esi/edi; mov edi,ecx; mov ecx,9; mov esi,edx; rep movsd; pop; ret` = a 36-byte copy
// vecOut[0] = this[0x48]; vecOut[1] = this[0x4C]; vecOut[2] = this[0x50];     // strictly in this order: read, write, read, write, read, write (the operands may overlap)
// return (vecOut & 0xFFFFFF00) | 1;                                           // `mov eax,[esp+0xc]` (vecOut) ... `mov al,1`
//
// EAX AT THE RET: the "no" path returns the vf191 result unchanged (the original calls it as `mov eax,[esi] ; push 0 ; call [eax+0x2fc]`, so a callee that writes only AL leaves the
// vtable pointer's upper bits there: the call is an inline-asm block that loads EAX like that). The "yes" path ends with AL = 1 and the upper 24 bits of the second argument pointer.
// Verified in the function lab (tests/lab/ZPlayer_vf362.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZPlayer_vf362(void* self, void* /*edx*/, void* matrixOut, void* vecOut) {
    uint32_t r;
    __asm {
        mov  ecx, self                                       // read BEFORE the push (the compiler may address C variables relative to ESP)
        push 0
        mov  eax, dword ptr [ecx]                            // EAX = the vtable pointer at the call, as in the original
        call dword ptr [eax + 0x2FC]                         // vf191(0), RET 4
        mov  r, eax
    }
    if ((r & 0xFFu) == 0u) return r;
    typedef void(__fastcall * CopyFn)(void* dst, const void* src);
    reinterpret_cast<CopyFn>(h2::resolveCall(0x005C2080))(matrixOut, static_cast<const uint8_t*>(self) + 0x24);
    const uint32_t v0 = rd<uint32_t>(self, 0x48);
    wr<uint32_t>(vecOut, 0, v0);
    const uint32_t v1 = rd<uint32_t>(self, 0x4C);
    wr<uint32_t>(vecOut, 4, v1);
    const uint32_t v2 = rd<uint32_t>(self, 0x50);
    wr<uint32_t>(vecOut, 8, v2);
    return (static_cast<uint32_t>(reinterpret_cast<uintptr_t>(vecOut)) & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
