// ZHM2CameraClass vtable slot 110 -- 0x004ED290 -- forwards one object (a stream / serializer) to the base method 0x004300F0, then calls 0x005BF900 on that object.
//
//   uint32_t __thiscall ZHM2CameraClass_vf110(ZHM2CameraClass* this, void* stream);   // RET 4; EAX = the result of the LAST call (0x005BF900 on the stream), see below
//
// 0x004300F0(this, stream)    -- __thiscall, 1 stack argument (RET 4; result kept: it is EAX when 0x005BF900 is called)
// return 0x005BF900(stream)   -- __thiscall on the stream (ECX = stream), no stack arguments; its EAX is what this function leaves in EAX
//
// EAX AT THE RET: 0x005BF900 does not always write EAX. When its first record byte is 0xFF it returns straight away with `mov al,[edx]` as the only write, i.e. EAX = (EAX AT ITS
// ENTRY & 0xFFFFFF00) | 0xFF. The EAX at its entry is, in the original, the result of the 0x004300F0 call (only `mov ecx,esi` sits between them). A C++ call cannot choose EAX,
// so the call goes through a small naked thunk that loads ECX and EAX first (ZHM2CameraClass_vf110_CallEax0).
//
// Verified in the function lab (tests/lab/ZHM2CameraClass_vf110.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- for an original __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZHM2CameraClass_vf110_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZHM2CameraClass_vf110(void* self, void* /*edx*/, void* stream) {
    const uint32_t r = h2::callThis<uint32_t>(0x004300F0, self, stream);
    return ZHM2CameraClass_vf110_CallEax0(h2::resolveCall(0x005BF900), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream)), r);
}

} // namespace h2::impl
