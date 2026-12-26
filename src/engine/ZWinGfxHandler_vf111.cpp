// ZWinGfxHandler vtable slot 111 -- 0x004BC130 -- copy / assign from another object: the base part (0x0042F6E0), then the 16 dwords at +0x60..+0x9C.
//
//   uint32_t __thiscall ZWinGfxHandler_vf111(ZWinGfxHandler* this, const ZWinGfxHandler* other);   // RET 4; EAX = other->0x9C (the last value copied)
//
// 1. callThis(0x0042F6E0, this, other)          (`jmp 0x0043F960`: __thiscall(this, other), RET 4; result ignored: every later `mov eax,..` overwrites EAX)
// 2. for off = 0x60, 0x64, ..., 0x9C:  v = *(uint32_t*)(other + off);  *(uint32_t*)(this + off) = v;     (a load and a store per dword, in this order, all AFTER the call)
// 3. return v of the last dword (`mov eax,[edi+0x9c] ; ... ; mov [esi+0x9c],eax ; ret 4`)
// Verified in the function lab (tests/lab/ZWinGfxHandler_vf111.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZWinGfxHandler_vf111(void* self, void* /*edx*/, void* other) {
    h2::callThis<uint32_t>(0x0042F6E0, self, other);
    uint32_t v = 0;
    for (uintptr_t off = 0x60; off <= 0x9C; off += 4) {
        v = rd<uint32_t>(other, off);
        wr<uint32_t>(self, off, v);
    }
    return v;
}

} // namespace h2::impl
