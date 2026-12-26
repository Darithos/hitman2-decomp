// ZCAMERA_CurrentRoom -- 0x004355C0 -- the room the camera is in: the cached room pointer at +0x18, or (when that is null) the engine object's current room.
//
//   uint32_t __thiscall ZCAMERA_CurrentRoom(void* this);        // plain RET, no stack argument; EAX = the room pointer (all of EAX is written on both paths)
//
//   r = [this+0x18];  if (r != 0) return r;
//   return [ [ [0x006A8C64] + 0x98 ] + 0xAD8 ];                 // g_pSysInterface (global POINTER, used unchecked) -> engine object -> +0xAD8
//
// Callers (0x004AAD78, 0x004AA383, 0x005EFC7E, 0x0049545A): `mov ecx,eax ; call`, nothing pushed, result read in EAX.
// Verified in the function lab (tests/lab/ZCAMERA_CurrentRoom.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZCAMERA_CurrentRoom(void* self, void* /*edx*/) {
    const uint32_t cached = h2::rd<uint32_t>(self, 0x18);
    if (cached != 0u) return cached;
    void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
    return h2::rd<uint32_t>(engine, 0xAD8);
}

} // namespace h2::impl
