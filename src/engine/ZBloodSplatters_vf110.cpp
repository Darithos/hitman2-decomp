// ZBloodSplatters vtable slot 110 -- 0x0044C130 -- read the object's properties from a property stream: two single values (this+0x28, this+0x2c), then an array of
// this->[+0x1C] values into the buffer at this->[+0x4C], then skip the rest of the record.
//
//   uint32_t __thiscall ZBloodSplatters_vf110(ZBloodSplatters* this, void* stream);     // RET 4; EAX = the result of the last call (0x005BF900), see below
//
// 0x0047E340(stream)                                    (__stdcall, a bare `ret 4` stub; result unused)
// 0x005C0150(stream, this + 0x28, 1)                    (__thiscall on the stream, RET 8: read 1 float into this+0x28; pushes 1 then the pointer, so C args = (dest, 1); result unused)
// 0x005C0150(stream, this + 0x2C, 1)                    (same for this+0x2C)
// r = 0x005C0240(stream, this->[+0x4C], this->[+0x1C])  (a `jmp 0x005C0460` stub, __thiscall, RET 8: read `count` ints into `dest`; C args = (the dword at +0x4C, the dword at +0x1C),
//                                                        both RE-READ from memory after the two 0x005C0150 calls; r is kept: it is the EAX that 0x005BF900 is entered with)
// return 0x005BF900(stream)                             (__thiscall, no stack args; its EAX stays in EAX at the RET and callers may read it)
//
// EAX AT THE RET: 0x005BF900 does not always write EAX. When the first record byte is 0xFF (or after the record-skip loop's early exits) it returns with `mov al,[edx]` as the only
// write, i.e. EAX = (EAX AT ITS ENTRY & 0xFFFFFF00) | AL. The EAX at its entry is the 0x005C0240 result (only `mov ecx,edi` sits between them; 0x005C0460 writes EAX fully on every path:
// `movzx eax,al` at 0x005C04D8). So that EAX must be preloaded: the call goes through a small naked thunk that loads ECX and EAX first (ZBloodSplatters_vf110_CallEax0). The other
// callees need nothing: 0x005C0150 writes EAX fully on every path (`movzx eax,al`), their results are overwritten, and 0x0047E340's `ret 4` leaves EAX alone but is followed by a callee that writes it.
// So the function never returns the caller's entry EAX: no entryEax parameter.
//
// Verified in the function lab (tests/lab/ZBloodSplatters_vf110.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- for an original __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZBloodSplatters_vf110_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZBloodSplatters_vf110(void* self, void* /*edx*/, void* stream) {
    h2::callStd<uint32_t>(0x0047E340, stream);
    h2::callThis<uint32_t>(0x005C0150, stream, static_cast<uint8_t*>(self) + 0x28, 1u);
    h2::callThis<uint32_t>(0x005C0150, stream, static_cast<uint8_t*>(self) + 0x2C, 1u);
    const uint32_t dest = rd<uint32_t>(self, 0x4C);
    const uint32_t count = rd<uint32_t>(self, 0x1C);
    const uint32_t r = h2::callThis<uint32_t>(0x005C0240, stream, dest, count);
    return ZBloodSplatters_vf110_CallEax0(h2::resolveCall(0x005BF900), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream)), r);
}

} // namespace h2::impl
