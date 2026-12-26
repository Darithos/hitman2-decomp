// ZBaseGeom::GetCen -- 0x005BCC50 -- copy the geometry's centre (three floats at this+0x30..0x38) into the caller's buffer.
//
//   void* __thiscall ZBaseGeom_GetCen(void* this, void* pOut);       // RET 4 (callers 0x004E151A, 0x00456FC5 ...: `push ecx ; mov ecx,obj ; call`); EAX = pOut (`mov eax,[esp+4]`, never overwritten)
//
//   [pOut+0] = [this+0x30];  [pOut+4] = [this+0x34];  [pOut+8] = [this+0x38];
//   return pOut;
//
// The copy is three dword loads/stores (NOT float loads: no FPU involved) and the original interleaves them (read, write, read, write, read, write): pOut may overlap the source (a buffer inside
// this), so the order is kept and each source dword is read AFTER the previous store.
// Verified in the function lab (tests/lab/ZBaseGeom_GetCen.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

void* __fastcall ZBaseGeom_GetCen(void* self, void* /*edx*/, void* pOut) {
    const uint32_t x = h2::rd<uint32_t>(self, 0x30);
    h2::wr<uint32_t>(pOut, 0, x);
    const uint32_t y = h2::rd<uint32_t>(self, 0x34);
    h2::wr<uint32_t>(pOut, 4, y);
    const uint32_t z = h2::rd<uint32_t>(self, 0x38);
    h2::wr<uint32_t>(pOut, 8, z);
    return pOut;
}

} // namespace h2::impl
