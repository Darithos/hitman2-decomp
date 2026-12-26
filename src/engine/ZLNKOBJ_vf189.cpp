// ZLNKOBJ vtable slot 189 -- 0x0047BD50 -- copy two 3-dword vectors out of the object that +0x08 points to.
// 
//   uint32_t __thiscall ZLNKOBJ_vf189(ZLNKOBJ* this, uint32_t outA[3], uint32_t outB[3]);   // RET 8; RETURNS the third dword read for outB (EAX = target2->+0x48, callers use it)
//
// outA = target->+0x30..+0x38, then target = this->+0x08 is read AGAIN, outB = target->+0x40..+0x48; dword by dword, in this order.
// EAX at the ret = target2->+0x48 as READ (the original keeps that dword in EAX and then stores it to outB[2]); not re-read after the store, outB may overlap it.
//
// Verified in the function lab (tests/lab/ZLNKOBJ_vf189.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLNKOBJ_vf189(void* self, void* /*edx*/, void* outA, void* outB) {
    void* target = rdp(self, 0x08);
    for (uintptr_t off = 0; off < 12; off += 4) wr<uint32_t>(outA, off, rd<uint32_t>(target, 0x30 + off));
    target = rdp(self, 0x08);                         // re-read: outA may have overwritten this->+0x08
    uint32_t last = 0;
    for (uintptr_t off = 0; off < 12; off += 4) { last = rd<uint32_t>(target, 0x40 + off); wr<uint32_t>(outB, off, last); }
    return last;
}

} // namespace h2::impl
