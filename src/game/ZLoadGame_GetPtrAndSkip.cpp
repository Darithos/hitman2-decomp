// ZLoadGame::GetPtrAndSkip(void**, unsigned) -- 0x0042BA50 (virtual) -- hand out a pointer into the load buffer and advance the cursor.
// 
//   uint32_t __thiscall ZLoadGame_GetPtrAndSkip(ZLoadGame* this, void** out, uint32_t n);   // RET 8; EAX = the NEW cursor (buf->+0x0C after the add), see below
// 
//   buf = this->+0x0C (a buffer object);   *out = buf->+0x0C + buf->+0x04;   buf = this->+0x0C (read again);   buf->+0x0C += n.
// The order of the stores and re-reads is kept exactly: it matters when `out` points into the objects involved.
//
// EAX AT THE RET: the last instructions are `MOV EAX,[ECX+0xC]; ADD EAX,EDX; MOV [ECX+0xC],EAX; POP ESI; RET 8`, i.e. the function returns the value it just stored as the
// new cursor (the re-read cursor + n, computed after the store to *out). It was `void` until 2026-10-11 (audit: eax=computed); callers may read it.
//
// Verified in the function lab (tests/lab/ZLoadGame_GetPtrAndSkip.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLoadGame_GetPtrAndSkip(void* self, void* /*edx*/, void* out, uint32_t n) {
    void* buf = rdp(self, 0x0C);
    const uint32_t base = rd<uint32_t>(buf, 0x0C);
    const uint32_t cursor = rd<uint32_t>(buf, 0x04);
    wr<uint32_t>(out, 0, base + cursor);
    buf = rdp(self, 0x0C);                            // re-read: `out` may have been this+0x0C
    const uint32_t cursor2 = rd<uint32_t>(buf, 0x0C) + n;
    wr<uint32_t>(buf, 0x0C, cursor2);
    return cursor2;                                   // EAX still holds the value that was just stored
}

} // namespace h2::impl
