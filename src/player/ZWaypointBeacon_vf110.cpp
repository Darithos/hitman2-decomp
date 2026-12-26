// ZWaypointBeacon vtable slot 110 -- 0x0050FEF0 -- read the beacon waypoint's properties from a property stream, each only when the next record has the expected type, then skip the record.
//
//   uint32_t __thiscall ZWaypointBeacon_vf110(ZWaypointBeacon* this, void* stream);  // RET 4; EAX = the result of the LAST call (0x005BF900), see below
//
// 0x0047E340(this, stream)                            (a bare `ret 4` stub, ECX = this at the call; result ignored)
// each check calls 0x005BF8E0(stream) (__thiscall, no stack args) and compares ONLY its AL:
//   AL == 0x0A -> 0x005C0250(stream, this + 0x18, 1)  (jmp thunk to 0x005C0330: reads a word;   __thiscall on the stream, 2 stack args, result ignored)
//   AL == 0x08 -> 0x005C0240(stream, this + 0x1E, 1)  (jmp thunk to 0x005C0460: reads a dword)
//   AL == 0x0A -> 0x005C0250(stream, this + 0x1A, 1)
//   AL == 0x03 -> 0x005C0460(stream, this + 0x22, 1)  (the only call whose result can reach the final EAX, see below)
// return 0x005BF900(stream);                          (__thiscall on the stream, no stack args)
// The calls go to the thunk addresses 0x005C0240 / 0x005C0250 exactly as the original does (not to their targets). The stream pointer is kept in ESI in the original and is never re-read.
//
// EAX AT THE RET: 0x005BF900 does not always write EAX. When its first record byte is 0xFF it returns straight away with `mov al,[edx]` as the only write, i.e. EAX = (EAX AT ITS
// ENTRY & 0xFFFFFF00) | 0xFF, and the EAX at its entry is, in the original, the result of the previous call: 0x005C0460's when the fourth type was 3, else the fourth 0x005BF8E0's (nothing
// touches EAX in between). A C++ call cannot choose EAX, so the call goes through a small naked thunk that loads ECX and EAX first.
// Verified in the function lab (tests/lab/ZWaypointBeacon_vf110.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- for an original __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZWaypointBeacon_vf110_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZWaypointBeacon_vf110(void* self, void* /*edx*/, void* stream) {
    uint8_t* const p = static_cast<uint8_t*>(self);
    h2::callThis<uint32_t>(0x0047E340, self, stream);
    if ((h2::callThis<uint32_t>(0x005BF8E0, stream) & 0xFFu) == 0x0Au) h2::callThis<uint32_t>(0x005C0250, stream, p + 0x18, 1u);
    if ((h2::callThis<uint32_t>(0x005BF8E0, stream) & 0xFFu) == 0x08u) h2::callThis<uint32_t>(0x005C0240, stream, p + 0x1E, 1u);
    if ((h2::callThis<uint32_t>(0x005BF8E0, stream) & 0xFFu) == 0x0Au) h2::callThis<uint32_t>(0x005C0250, stream, p + 0x1A, 1u);
    uint32_t r = h2::callThis<uint32_t>(0x005BF8E0, stream);
    if ((r & 0xFFu) == 0x03u) r = h2::callThis<uint32_t>(0x005C0460, stream, p + 0x22, 1u);
    return ZWaypointBeacon_vf110_CallEax0(h2::resolveCall(0x005BF900), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream)), r);
}

} // namespace h2::impl
