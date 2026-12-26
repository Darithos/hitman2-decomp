// FUN_004579a0 -- 0x004579A0 (53 bytes) -- zmovement: copy the dword g_pSysInterface->0x38 into this->0xC (unless they are the same address), select entry
// `idx` of the 8-byte table at this+0x18 as current (this->4) when its first dword is non-zero, and return the first dword of the current entry (0 if the
// current index is negative).
//
//   uint32_t __thiscall FUN_004579a0(void* this, int32_t idx);   // RET 4; reads ECX first. Referenced only as data: the table 0x00646600 (several slots) and the
//                                                               // dwords 0x00646604 / 0x00646610 (no direct caller).
//
//   src = [0x006A8C64] + 0x38 ; dst = this + 0xC ; if (dst != src) *dst = *src ;
//   if (this->(0x18 + idx*8)) this->4 = idx ;
//   cur = this->4 ; return cur < 0 ? 0 : this->(0x18 + cur*8) ;   // EAX set on both paths (`xor eax,eax` / the loaded dword)
// Global read: 0x006A8C64 (used as a pointer; the scan lists it without PTR because only `add eax,0x38` follows the load). No calls.
// Verified in the function lab (tests/lab/FUN_004579a0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_004579a0(void* self, void* /*edx*/, int32_t idx) {
    uint8_t* const t = static_cast<uint8_t*>(self);
    uint8_t* const src = static_cast<uint8_t*>(h2::gp(0x006A8C64)) + 0x38;
    uint8_t* const dst = t + 0xC;
    if (dst != src) h2::wr<uint32_t>(dst, 0, h2::rd<uint32_t>(src, 0));
    if (h2::rd<uint32_t>(t + idx * 8, 0x18) != 0) h2::wr<int32_t>(t, 4, idx);
    const int32_t cur = h2::rd<int32_t>(t, 4);
    if (cur < 0) return 0u;
    return h2::rd<uint32_t>(t + cur * 8, 0x18);
}

} // namespace h2::impl
