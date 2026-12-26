// ZGateLightSpotMaster vtable slot 110 -- 0x00444330 -- read the light's properties from a property stream (spot-light base read, one value stored as a stream argument, then skip the rest).
//
//   uint32_t __thiscall ZGateLightSpotMaster_vf110(ZGateLightSpotMaster* this, void* stream);   // RET 4; EAX = the result of the last call (0x005BF900), see below
//
// 0x00442E70(this, stream)                 (__thiscall: it forwards ECX to the base read 0x00442B80; RET 4; result ignored)
// 0x005C08F0(stream, [this + 0x1C])        (__thiscall on the stream, RET 4; the dword at this+0x1C is read AFTER the 0x00442E70 call and pushed by value; result kept: it is EAX
//                                           when 0x005BF900 is called. 0x005C08F0 always ends with `lea eax,[ebx-4]`, a full EAX)
// return 0x005BF900(stream)                (__thiscall, no stack args, plain RET; its EAX stays in EAX at the RET and callers may read it)
//
// EAX AT THE RET: 0x005BF900 does not always write EAX. When the first record byte of the stream is 0xFF it returns straight away with `mov al,[edx]` as the only write, i.e.
// EAX = (EAX AT ITS ENTRY & 0xFFFFFF00) | 0xFF. The EAX at its entry is, in the original, the result of the 0x005C08F0 call (only `mov ecx,edi` sits between them). A C++ call cannot
// choose EAX, so the call goes through a small naked thunk that loads ECX and EAX first (ZGateLightSpotMaster_vf110_CallEax0), exactly like ZItemAmmo_vf110.
//
// Verified in the function lab (tests/lab/ZGateLightSpotMaster_vf110.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- for an original __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZGateLightSpotMaster_vf110_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZGateLightSpotMaster_vf110(void* self, void* /*edx*/, void* stream) {
    h2::callThis<uint32_t>(0x00442E70, self, stream);
    const uint32_t v = rd<uint32_t>(self, 0x1C);
    const uint32_t r = h2::callThis<uint32_t>(0x005C08F0, stream, v);
    return ZGateLightSpotMaster_vf110_CallEax0(h2::resolveCall(0x005BF900), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream)), r);
}

} // namespace h2::impl
