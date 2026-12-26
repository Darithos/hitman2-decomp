// ZWaypointCover vtable slot 5 -- 0x0050EDB0 -- save the cover waypoint into a save-game stream: base part first, then the two own fields.
//
//   uint32_t __thiscall ZWaypointCover_vf005(ZWaypointCover* this, ZSaveGame* stream);        // RET 4; success flag in AL, see "EAX" below
//
// r1 = 0x0043BBF0(this, stream)               (ZGEOM_vf005 = base-class save, __thiscall, RET 4)
// if (AL(r1) == 0) return r1;                 (early RET: EAX = r1 untouched, bits 8..31 are the callee's)
// 0x0042BDC0(stream, *(uint32_t*)(this + 0x18))        (ZSaveGame operator<<(int), __thiscall on the STREAM, RET 4; result ignored)
// r3 = 0x0042BE00(stream, *(uint8_t*)(this + 0x20))    (ZSaveGame operator<<(bool), __thiscall on the stream, RET 4; the byte is zero-extended: xor ecx,ecx; mov cl,[esi+0x20])
// AL = 1; return                              -> EAX = (r3 & 0xFFFFFF00) | 1: only AL is written, bits 8..31 stay whatever the LAST call (0x0042BE00) left in EAX.
//
// The fields at +0x18 / +0x20 are read AFTER the preceding call (memory is re-read, not cached). EAX is built from r3 on purpose (not a bool, not 0/1): a caller that
// tests all of EAX would otherwise see different bits than with the original.
// Verified in the function lab (tests/lab/ZWaypointCover_vf005.cpp), full 32-bit EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZWaypointCover_vf005(void* self, void* /*edx*/, void* stream) {
    const uint32_t r1 = h2::callThis<uint32_t>(0x0043BBF0, self, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream)));
    if ((r1 & 0xFFu) == 0u) return r1;
    h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, 0x18));
    const uint32_t r3 = h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(rd<uint8_t>(self, 0x20)));
    return (r3 & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
