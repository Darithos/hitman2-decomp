// ZROOM_SetAttachedDrawBaseGeom -- 0x0044E4B0 -- convert a geom reference through the engine object's geom buffer (0x00424300) and store the result at +0xB3.
//
//   uint32_t __thiscall ZROOM_SetAttachedDrawBaseGeom(void* this, uint32_t ref);       // RET 4; EAX = the conversion result
//
//   eng = [ [0x006A8C64] + 0x98 ];                    // g_pSysInterface (global POINTER, unchecked) -> engine object
//   r = 0x00424300(eng, ref);                         // __thiscall, one stack argument: `mov ecx,[ecx+4] ; jmp 0x00428370` (RET 4), writes all of EAX on every path
//   [this+0xB3] = r;                                  // unaligned dword store
//   return r;
//
// Only caller 0x00499D5D (FUN_00499C10): `mov ecx,esi ; push ref ; call`.
// Verified in the function lab (tests/lab/ZROOM_SetAttachedDrawBaseGeom.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZROOM_SetAttachedDrawBaseGeom(void* self, void* /*edx*/, uint32_t ref) {
    void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t r = h2::callThis<uint32_t>(0x00424300, eng, ref);
    h2::wr<uint32_t>(self, 0xB3, r);
    return r;
}

} // namespace h2::impl
