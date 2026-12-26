// ZIKHAND_GetOffset -- 0x00480110 -- zlnkwhands.cpp: copy the 3-float offset stored (unaligned) at this+0x5A/+0x5E/+0x62 into the vector `out`; when the hand type this+0x56 is 0x11 and the NAME of the
// second argument ([obj+4], or the empty-name constant 0x00684A94 when it is null) equals (case-insensitive, 0x00619070 = __strcmpi, __cdecl, RET plain) the string 0x006878CC or the string
// 0x006878C4, the offset is replaced by (0, -8.0f, 0) (0xC1000000).
//
//   uint32_t __thiscall ZIKHAND_GetOffset(void* this, float* out, void* obj);    // RET 8; EAX: see below (all of EAX on every path)
//
//   out[0..2] = [this+0x5A], [this+0x5E], [this+0x62] ;
//   if ([this+0x56] != 0x11) return [this+0x62] ;                                // EAX = the value loaded for out[2]
//   name = [obj+4] ? [obj+4] : 0x00684A94 ;  r = strcmpi(name, 0x006878CC) ;
//   if (r != 0) { name = [obj+4] (RE-READ) ? ... : 0x00684A94 ; r = strcmpi(name, 0x006878C4) ;  if (r != 0) return r ; }
//   out = {0, 0xC1000000, 0} ;  return r (= 0 : the last call returned 0, the stores do not touch EAX)
//
// EAX = the last strcmpi result (or the [this+0x62] load): 0x00619070 ends `movsx eax,al` / `sbb eax,eax ; sbb eax,-1` / the loop's value, i.e. it writes ALL of EAX on every path (read in its asm).
// The vtable-only convention (no direct caller) comes from the asm: ECX = this, two stack arguments, RET 8. PS2 twin not needed.
// Verified in the function lab (tests/lab/ZIKHAND_GetOffset.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZIKHAND_GetOffset(void* self, void* /*edx*/, void* out, void* obj) {
    uint32_t eax = h2::rd<uint32_t>(self, 0x5A);
    h2::wr<uint32_t>(out, 0, eax);
    const uint32_t y = h2::rd<uint32_t>(self, 0x5E);
    h2::wr<uint32_t>(out, 4, y);
    eax = h2::rd<uint32_t>(self, 0x62);
    h2::wr<uint32_t>(out, 8, eax);
    if (h2::rd<uint32_t>(self, 0x56) != 0x11u) return eax;
    uint32_t name = h2::rd<uint32_t>(obj, 4);
    if (name == 0u) name = 0x00684A94u;
    eax = h2::callCdecl<uint32_t>(0x00619070, name, 0x006878CCu);
    if (eax != 0u) {
        name = h2::rd<uint32_t>(obj, 4);
        if (name == 0u) name = 0x00684A94u;
        eax = h2::callCdecl<uint32_t>(0x00619070, name, 0x006878C4u);
        if (eax != 0u) return eax;
    }
    h2::wr<uint32_t>(out, 0, 0u);
    h2::wr<uint32_t>(out, 4, 0xC1000000u);
    h2::wr<uint32_t>(out, 8, 0u);
    return eax;
}

} // namespace h2::impl
