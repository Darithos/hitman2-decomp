// ZBloodSpray vtable slot 110 -- 0x0042CFF0 -- read the object's property from a property stream: one value into this+0x18, then skip the rest of the record.
//
//   uint32_t __thiscall ZBloodSpray_vf110(ZBloodSpray* this, void* stream);             // RET 4; EAX = the result of the last call (0x005BF900), see below
//
// 0x0047E340(stream)                      (__stdcall, a bare `ret 4` stub; result unused)
// r = 0x005C0240(stream, this + 0x18, 1)  (a `jmp 0x005C0460` stub, __thiscall on the stream, RET 8: read 1 int into this+0x18; pushes 1 then the pointer, so C args = (dest, 1);
//                                          r is kept: it is the EAX that 0x005BF900 is entered with)
// return 0x005BF900(stream)               (__thiscall, no stack args; its EAX stays in EAX at the RET and callers may read it)
//
// EAX AT THE RET: 0x005BF900 does not always write EAX. When the first record byte is 0xFF (or after the record-skip loop's early exits) it returns with `mov al,[edx]` as the only
// write, i.e. EAX = (EAX AT ITS ENTRY & 0xFFFFFF00) | AL. The EAX at its entry is the 0x005C0240 result (only `mov ecx,edi` sits between them; 0x005C0460 writes EAX fully on every path:
// `movzx eax,al` at 0x005C04D8). So that EAX must be preloaded: the call goes through a small naked thunk that loads ECX and EAX first (ZBloodSpray_vf110_CallEax0). 0x0047E340's `ret 4`
// leaves EAX alone but is followed by 0x005C0240 which writes it, so the function never returns the caller's entry EAX: no entryEax parameter.
//
// Verified in the function lab (tests/lab/ZBloodSpray_vf110.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- for an original __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZBloodSpray_vf110_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZBloodSpray_vf110(void* self, void* /*edx*/, void* stream) {
    h2::callStd<uint32_t>(0x0047E340, stream);
    const uint32_t r = h2::callThis<uint32_t>(0x005C0240, stream, static_cast<uint8_t*>(self) + 0x18, 1u);
    return ZBloodSpray_vf110_CallEax0(h2::resolveCall(0x005BF900), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream)), r);
}

} // namespace h2::impl
