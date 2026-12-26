// CHM2Control_HM2Load -- 0x00533D60 (gfxhandler_hitman2.cpp; direct callers Load at 0x005343FE / 0x0053459E) -- read the control's two data dwords this+4 and this+8 from a load game.
//
//   uint32_t __thiscall CHM2Control_HM2Load(void* this, void* load);     // RET 4; EAX = (result of the last operator>> & 0xFFFFFF00) | 1  (`mov al,1` after the last call)
//
//   *load >> &dword[this + 4];      // 0x0042BDE0 (ZLoadGame::operator>>(int*)): __thiscall ECX = load, 1 stack argument = a pointer (RET 4); returns `this` (ESI) in full
//   *load >> &dword[this + 8];
//   return 1;                       // only AL: bits 8..31 are the second call's result (the load object pointer)
//
// PS2 twin: operator>>(load, this+4); operator>>(load, this+8); return 1. Callee-EAX: 0x0042BDE0 ends `mov eax,esi ; pop esi ; ret 4`: it writes all of EAX, so the plain call result is
// what the original has in EAX bits 8..31.
// Verified in the function lab (tests/lab/CHM2Control_HM2Load.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CHM2Control_HM2Load(void* self, void* /*edx*/, void* load) {
    uint8_t* const base = static_cast<uint8_t*>(self);
    h2::callThis<uint32_t>(0x0042BDE0, load, base + 4);
    const uint32_t r = h2::callThis<uint32_t>(0x0042BDE0, load, base + 8);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
