// CHM2Control_HM2Save -- 0x00533D30 (gfxhandler_hitman2.cpp; direct callers Save at 0x005343CE / 0x0053456E) -- write the control's two data dwords this+4 and this+8 to a save game.
//
//   uint32_t __thiscall CHM2Control_HM2Save(void* this, void* save);     // RET 4; EAX = (result of the last operator<< & 0xFFFFFF00) | 1  (`mov al,1` after the last call)
//
//   *save << dword[this + 4];       // 0x0042BDC0 (ZSaveGame::operator<<(int)): __thiscall ECX = save, 1 stack argument (RET 4); returns `this` (ESI) in full
//   *save << dword[this + 8];       // [this+8] is RE-READ after the first call (`mov ecx,[esi+8]`), the save object may be this object's neighbour
//   return 1;                       // only AL: bits 8..31 are the second call's result (the save object pointer)
//
// PS2 twin: operator<<(save, this+4); operator<<(save, this+8); return 1. Callee-EAX: 0x0042BDC0 ends `mov eax,esi ; pop esi ; ret 4`: it writes all of EAX, so the plain call result is
// what the original has in EAX bits 8..31.
// Verified in the function lab (tests/lab/CHM2Control_HM2Save.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CHM2Control_HM2Save(void* self, void* /*edx*/, void* save) {
    h2::callThis<uint32_t>(0x0042BDC0, save, h2::rd<uint32_t>(self, 4));
    const uint32_t r = h2::callThis<uint32_t>(0x0042BDC0, save, h2::rd<uint32_t>(self, 8));
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
