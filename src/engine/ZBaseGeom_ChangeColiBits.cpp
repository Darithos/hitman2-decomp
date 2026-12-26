// ZBaseGeom_ChangeColiBits -- 0x005BBF50 -- zbasegeom: set / clear the low byte of the collision-bit word [this+0x3C], recursing into the child chain when bits were set.
//
//   uint32_t __thiscall ZBaseGeom_ChangeColiBits(void* this, uint32_t setBits, uint32_t clearBits);   // RET 8; ECX read
//
//   v = ((~clearBits & [this+0x3C]) | setBits) & 0xFF ;  [this+0x3C] = ([this+0x3C] & ~0xFF) | v   (the original writes byte 0 = 0, re-reads the dword, ORs v: same post-state)
//   if ((uint8_t)setBits != 0) for (p = [this+0x50]; p; p = [p+0x50]) ZBaseGeom_ChangeColiBits(p, setBits, 0)   (direct call to 0x005BBF50, p re-read after each call)
// EAX AT THE RET: v when the loop is not entered, otherwise the result of the last recursive call (every path of the callee writes all of EAX: its last write is `and eax,0xff`
// or its own last call), returned as is.
// The original has a 3-byte `lea ecx,[ecx]` (005BBF7D..F) before the loop head: executed once on the way in, not reproduced.
// Verified in the function lab (tests/lab/ZBaseGeom_ChangeColiBits.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZBaseGeom_ChangeColiBits(void* self, void* /*edx*/, uint32_t setBits, uint32_t clearBits) {
    uint32_t v = ((~clearBits & h2::rd<uint32_t>(self, 0x3C)) | setBits) & 0xFFu;
    h2::wr<uint8_t>(self, 0x3C, 0);
    h2::wr<uint32_t>(self, 0x3C, h2::rd<uint32_t>(self, 0x3C) | v);
    if ((uint8_t)setBits == 0) return v;
    void* p = h2::rdp(self, 0x50);
    if (!p) return v;
    uint32_t r = v;
    do {
        r = h2::callThis<uint32_t>(0x005BBF50, p, setBits, 0u);
        p = h2::rdp(p, 0x50);
    } while (p);
    return r;
}

} // namespace h2::impl
