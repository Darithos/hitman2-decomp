// ZWaypointBeacon vtable slot 83 -- 0x0050FEB0 -- register a ZMsg (name at 0x00687EE0, text at 0x0068E3D4) with the engine object, store its id in the WORD at this+0x1C, then call this.vf62(0x20, 0).
//
//   uint32_t __thiscall ZWaypointBeacon_vf083(ZWaypointBeacon* this);      // plain RET; EAX = the result of the virtual call (vtable +0xF8)
//
// eng = [0x006A8C64]->0x98;                                       // g_pSysInterface (global POINTER, used unchecked)
// id  = eng.0x004206E0(0x00687EE0 /*ADDRESS*/, 0, 0x0068E3D4 /*ADDRESS*/, 0x260);   // RegisterZMsg, __thiscall, 4 stack args (RET 16); returns a ushort: only AX is used
// word [this+0x1C] = AX;                                          // 16-bit store (bytes +0x1E/+0x1F untouched)
// return this.vf62(0x20, 0);                                      // vtable +0xF8 (slot 62), __thiscall, 2 stack args (RET 8: ZGEOM_vf062 at 0x0043D610)
// Callee-EAX: the returned EAX is the slot-62 result. The receiver is `this` (class ZWaypointBeacon, parents ZSTDOBJ/ZGEOM, no children), and in all three vtables slot 62 is 0x0043D610
// (ZGEOM_vf062, data\vtables_raw.json): its only `ret` is preceded by `mov eax,esi` (ESI set on every path that reaches it), so it always writes the full EAX. A plain vcall is therefore exact.
// Globals: 0x006A8C64 (read, pointer); 0x00687EE0 and 0x0068E3D4 are passed by ADDRESS only (the callee is mocked in the lab).
// Verified in the function lab (tests/lab/ZWaypointBeacon_vf083.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZWaypointBeacon_vf083(void* self, void* /*edx*/) {
    void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t id = h2::callThis<uint32_t>(0x004206E0, eng, h2::gaddr(0x00687EE0), 0u, h2::gaddr(0x0068E3D4), 0x260u);
    h2::wr<uint16_t>(self, 0x1C, static_cast<uint16_t>(id));
    return h2::vcall<uint32_t>(self, 0xF8 / 4, 0x20u, 0u);
}

} // namespace h2::impl
