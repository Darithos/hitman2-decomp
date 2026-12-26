// FUN_00429920 -- 0x00429920 -- geombuffer.cpp (module guess): fill the buffer [this+0x39] through 0x00429AA0 and store the sum of the two
// 16-bit halves of its result into *out; returns the buffer pointer. A virtual method (tables 0x0063F598 / 0x0063F5F8 hold it; no direct caller),
// census r1225 (no Ghidra function).
//
//   uint32_t __thiscall FUN_00429920(void* this, uint32_t* out, uint32_t key);   // RET 8; reads ECX first (this)
//
//   r = 0x00429AA0(this, [this+0x39], key) ;    // __thiscall, RET 8 (reads ECX first): fills the buffer, returns (count << 16) | start
//   *out = (r >> 16) + (r & 0xFFFF) ;
//   return [this+0x39] ;                         // RE-READ after the call (the original loads it again)
// EAX AT THE RET: the dword [this+0x39] re-read after the call (all 32 bits). 0x00429AA0 writes all of EAX on every path (`xor eax,eax` at entry,
// `shl eax,16 ; or eax,esi` at its only ret), so its result needs no preload.
// Verified in the function lab (tests/lab/FUN_00429920.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00429920(void* self, void* /*edx*/, void* out, uint32_t key) {
    const uint32_t r = h2::callThis<uint32_t>(0x00429AA0, self, h2::rd<uint32_t>(self, 0x39), key);
    h2::wr<uint32_t>(out, 0, (r >> 16) + (r & 0xFFFFu));
    return h2::rd<uint32_t>(self, 0x39);
}

} // namespace h2::impl
