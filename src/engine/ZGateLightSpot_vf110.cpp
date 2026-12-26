// ZGateLightSpot vtable slot 110 -- 0x00443EE0 -- read the light's properties from a property stream (spot-light base read, then two ints into this+0x1C and this+0x20).
//
//   uint32_t __thiscall ZGateLightSpot_vf110(ZGateLightSpot* this, void* stream);   // RET 4; EAX = the result of the last call (0x005BF900), see below
//
// 0x00442E70(this, stream)                 (__thiscall: it forwards ECX to the base read 0x00442B80; RET 4; result ignored)
// 0x005C0240(stream, this + 0x1C, 1)       (__thiscall on the stream, a 5-byte `jmp 0x005C0460` stub: RET 8 = 2 stack args (dest, count); result ignored: the next call overwrites EAX)
// 0x005C0240(stream, this + 0x20, 1)       (same callee; result kept: it is EAX when 0x005BF900 is called. 0x005C0460 always writes a full EAX: its only RET follows a `movzx eax,al`)
// return 0x005BF900(stream)                (__thiscall, no stack args, plain RET; its EAX stays in EAX at the RET and callers may read it)
//
// EAX AT THE RET: 0x005BF900 does not always write EAX. When the first record byte of the stream is 0xFF it returns straight away with `mov al,[edx]` as the only write, i.e.
// EAX = (EAX AT ITS ENTRY & 0xFFFFFF00) | 0xFF. The EAX at its entry is, in the original, the result of the second 0x005C0240 call (only `mov ecx,edi` sits between them). A C++ call
// cannot choose EAX, so the call goes through a small naked thunk that loads ECX and EAX first (ZGateLightSpot_vf110_CallEax0), exactly like ZItemAmmo_vf110.
//
// Verified in the function lab (tests/lab/ZGateLightSpot_vf110.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- for an original __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZGateLightSpot_vf110_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZGateLightSpot_vf110(void* self, void* /*edx*/, void* stream) {
    h2::callThis<uint32_t>(0x00442E70, self, stream);
    h2::callThis<uint32_t>(0x005C0240, stream, static_cast<uint8_t*>(self) + 0x1C, 1u);
    const uint32_t r = h2::callThis<uint32_t>(0x005C0240, stream, static_cast<uint8_t*>(self) + 0x20, 1u);
    return ZGateLightSpot_vf110_CallEax0(h2::resolveCall(0x005BF900), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream)), r);
}

} // namespace h2::impl
