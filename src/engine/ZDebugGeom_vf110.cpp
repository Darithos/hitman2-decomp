// ZDebugGeom vtable slot 110 -- 0x00439ED0 -- read one int from a property stream into a scratch dword and skip to the next record. `this` is NOT used.
//
//   uint32_t __thiscall ZDebugGeom_vf110(ZDebugGeom* this /*unused*/, void* stream);       // RET 4; EAX = the result of the last call (0x005BF900), see below
//
// 0x0047E340(stream)                                (__stdcall, RET 4, no ECX: a one-instruction stub `ret 4`; result unused)
// 0x005C0460(stream, &slot, 1)                      (__thiscall on the stream: read 1 int into *slot; result kept: it is EAX when 0x005BF900 is called). The original passes the
//                                                   address of its OWN STACK ARGUMENT slot (`lea eax,[esp+0xc]`); here a local dword holding `stream` plays that role (the callee
//                                                   writes exactly one dword there: count = 1; the original does not read the slot again, ESI keeps `stream`).
// return 0x005BF900(stream)                         (__thiscall, no stack args; its EAX stays in EAX at the RET and callers may read it)
//
// EAX AT THE RET: 0x005BF900 does not always write EAX. When its first record byte is 0xFF it returns straight away with `mov al,[edx]` as the only write, i.e. EAX = (EAX AT ITS
// ENTRY & 0xFFFFFF00) | 0xFF. The EAX at its entry is, in the original, the result of the 0x005C0460 call (only `mov ecx,esi` sits between them). A C++ call cannot choose EAX,
// so the call goes through a small naked thunk that loads ECX and EAX first (ZDebugGeom_vf110_CallEax0). 0x005C0460 itself always writes the whole of EAX (`movzx eax,al`
// in every iteration), so a plain call is right for it; 0x0047E340 never writes EAX but 0x005C0460 overwrites it afterwards.
// Verified in the function lab (tests/lab/ZDebugGeom_vf110.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- for an original __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZDebugGeom_vf110_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZDebugGeom_vf110(void* /*self*/, void* /*edx*/, void* stream) {
    h2::callStd<void>(0x0047E340, stream);
    uint32_t slot = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream));   // the dword the stream reader overwrites (the original's stack argument)
    const uint32_t r = h2::callThis<uint32_t>(0x005C0460, stream, &slot, 1u);
    return ZDebugGeom_vf110_CallEax0(h2::resolveCall(0x005BF900), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream)), r);
}

} // namespace h2::impl
