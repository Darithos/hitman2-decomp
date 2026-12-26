// ZWaypointAlarm vtable slot 110 -- 0x005101F0 -- read the alarm waypoint's properties from a property stream: type-checked ints into this+0x18 and this+0x1C, then skip the record.
//
//   uint32_t __thiscall ZWaypointAlarm_vf110(ZWaypointAlarm* this, void* stream);   // RET 4; EAX = the result of the LAST call (0x005BF900), see below
//
// 0x0047E340(this, stream)                            (a bare `ret 4` stub, ECX = this at the call; result ignored)
// if (AL(0x005BF8E0(stream)) == 3) 0x005C0460(stream, this + 0x18, 1);       (__thiscall on the stream, 2 stack args; result ignored)
// r = 0x005BF8E0(stream);   uint32_t v = (uint32_t)stream;                    (only AL of the type result is compared with 3)
// if (AL(r) == 3) r = 0x005C0460(stream, &v, 1);
// this->0x1C = v;
// return 0x005BF900(stream);                          (__thiscall on the stream, no stack args)
//
// THE LOCAL `v` IS THE ORIGINAL'S OWN ARGUMENT SLOT: `lea ecx,[esp+0x10]` after `push 1` is the address of [esp+4] at entry, i.e. the `stream` argument itself, which the second
// 0x005C0460 call overwrites with the int it reads. `mov edx,[esp+0xC]` then re-reads that slot. So when the second type byte is NOT 3 (or the callee writes nothing) this+0x1C receives
// the stream POINTER, not a value from the stream. The stream pointer used for every call is kept in ESI, never re-read from the slot. v is a 4-byte slot (the callee writes 4 bytes).
//
// EAX AT THE RET: 0x005BF900 does not always write EAX. When its first record byte is 0xFF it returns straight away with `mov al,[edx]` as the only write, i.e. EAX = (EAX AT ITS
// ENTRY & 0xFFFFFF00) | 0xFF, and the EAX at its entry is, in the original, the result of the previous call: 0x005C0460's when the second type was 3, else the second 0x005BF8E0's (nothing
// touches EAX in between). A C++ call cannot choose EAX, so the call goes through a small naked thunk that loads ECX and EAX first.
// Verified in the function lab (tests/lab/ZWaypointAlarm_vf110.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- for an original __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZWaypointAlarm_vf110_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZWaypointAlarm_vf110(void* self, void* /*edx*/, void* stream) {
    h2::callThis<uint32_t>(0x0047E340, self, stream);
    if ((h2::callThis<uint32_t>(0x005BF8E0, stream) & 0xFFu) == 3u)
        h2::callThis<uint32_t>(0x005C0460, stream, static_cast<uint8_t*>(self) + 0x18, 1u);
    uint32_t r = h2::callThis<uint32_t>(0x005BF8E0, stream);
    uint32_t v = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream));            // the argument slot the original reuses as the destination
    if ((r & 0xFFu) == 3u) r = h2::callThis<uint32_t>(0x005C0460, stream, &v, 1u);
    wr<uint32_t>(self, 0x1C, v);
    return ZWaypointAlarm_vf110_CallEax0(h2::resolveCall(0x005BF900), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream)), r);
}

} // namespace h2::impl
