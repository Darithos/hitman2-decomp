// ZCloth vtable slot 54 -- 0x00436DA0 -- call the cloth draw routine 0x00436E40 with a REVERSED-ROW copy of a 3x3 float matrix, and put the shape's dword at +0x6C back afterwards.
//
//   uint32_t __thiscall ZCloth_vf054(ZCloth* this, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, const uint32_t* m /*9 dwords*/, uint32_t a6, uint32_t a7);
//                                                                       // RET 0x1c (7 stack args); a1 and a2 are never read; EAX = the shape pointer this->0x8 (RE-READ after the call)
//
// shape = this->0x8;  saved = shape->0x6C                               (read first, before the matrix)
// float loc[9]  (36 bytes = exactly the original's local room `sub esp,0x24`; its address goes to game code, so it must be that big)
//   loc[0..2] = m[6..8]   loc[3..5] = m[3..5]   loc[6..8] = m[0..2]     (the three 3-dword rows are copied in reverse order; dword copies, no x87)
// 0x00436E40(this, a3, a4, loc, a6, a7)                                 (__thiscall, RET 0x14; the arguments pushed a7, a6, loc, a4, a3; the result is ignored)
// this->0x8 ->0x6C = saved                                              (this->0x8 is read AGAIN: the callee may have replaced it, then the NEW shape gets the old value)
// return that same this->0x8 value                                      (`mov eax,[esi+8]` is the last thing that writes EAX, full dword; ONE read serves the store and the return)
//
// Verified in the function lab (tests/lab/ZCloth_vf054.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZCloth_vf054(void* self, void* /*edx*/, uint32_t /*a1*/, uint32_t /*a2*/, uint32_t a3, uint32_t a4, const void* m, uint32_t a6, uint32_t a7) {
    const uint32_t saved = rd<uint32_t>(rdp(self, 0x8), 0x6C);
    uint32_t loc[9];                                                  // 36 bytes, as in the original frame
    loc[6] = rd<uint32_t>(m, 0x00);
    loc[7] = rd<uint32_t>(m, 0x04);
    loc[8] = rd<uint32_t>(m, 0x08);
    loc[3] = rd<uint32_t>(m, 0x0C);
    loc[4] = rd<uint32_t>(m, 0x10);
    loc[5] = rd<uint32_t>(m, 0x14);
    loc[0] = rd<uint32_t>(m, 0x18);
    loc[1] = rd<uint32_t>(m, 0x1C);
    loc[2] = rd<uint32_t>(m, 0x20);
    h2::callThis<uint32_t>(0x00436E40, self, a3, a4, static_cast<const void*>(loc), a6, a7);
    const uint32_t shapeNow = rd<uint32_t>(self, 0x8);                // ONE read: the same register value is stored through and returned
    wr<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(shapeNow)), 0x6C, saved);
    return shapeNow;
}

} // namespace h2::impl
