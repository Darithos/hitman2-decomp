// ZWINOBJSPRITEHOLDER vtable slot 26 -- 0x005AE660 -- allocate and 0x22-fill a (count*4+0x10)-byte block for this holder, or return the embedded node when the list head is empty.
//
//   uint32_t __thiscall ZWINOBJSPRITEHOLDER_vf026(ZWINOBJSPRITEHOLDER* this);    // RET (no stack argument); EAX = this+0x1C, or the new block p
//
//   if (this->0x04 == 0) return this + 0x1C;                     // `lea eax,[esi+0x1c]`
//   cell  = [0x006643CC]; alloc = [cell];                        // .rdata constant 0x006A8C58 -> the allocator-pointer global
//   n     = this->0x10 * 4 + 0x10;                               // first read of this->0x10
//   p     = alloc ? alloc->slot1(n)                              // `mov edx,[ecx]; push eax; call [edx+4]`
//                 : 0x005A0D7B(n & 0x1FFFFFFF);                  // cdecl malloc, `add esp,4` (the size is masked on this path only)
//   n2    = this->0x10 * 4 + 0x10;                               // this->0x10 RE-READ after the call (the callee may have changed it)
//   fill n2/4 dwords of 0x22222222 at p (rep stosd), then n2&3 bytes of 0x22 (rep stosb; n2&3 is always 0)
//   return p;                                                    // `mov eax,edx`
//
// EAX AT THE RET: p (the allocation result, copied through EDX) or this+0x1C; never a callee's EAX untouched: the allocator result is used as a pointer.
// ARITY: allocator slot 1 = 0x0041B630 (RET 4, shared with ZWINOBJSPRITEHOLDER_vf038); 0x005A0D7B is __cdecl (the caller pops: `add esp,4`).
// Globals: 0x006643CC is .rdata (constant, read with g<>); the allocator global 0x006A8C58 is reached THROUGH it (the lab test declares it as a pointer fixture).
// NOT DRIVEN BY THE LAB: p == 0 (the original writes to page 0 and crashes; so does this version).
// Verified in the function lab (tests/lab/ZWINOBJSPRITEHOLDER_vf026.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline void* PP(uint32_t p) { return reinterpret_cast<void*>(static_cast<uintptr_t>(p)); }
inline uint32_t P(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZWINOBJSPRITEHOLDER_vf026(void* self, void* /*edx*/) {
    if (h2::rd<uint32_t>(self, 4) == 0u) return P(self) + 0x1Cu;
    const void* const alloc = h2::rdp(PP(h2::g<uint32_t>(0x006643CC)), 0);
    const uint32_t n = h2::rd<uint32_t>(self, 0x10) * 4u + 0x10u;
    uint32_t p;
    if (alloc != nullptr) {
        p = h2::vcall<uint32_t>(alloc, 1, n);
    } else {
        p = h2::callCdecl<uint32_t>(0x005A0D7B, n & 0x1FFFFFFFu);
    }
    const uint32_t n2 = h2::rd<uint32_t>(self, 0x10) * 4u + 0x10u;
    void* const o = PP(p);
    const uint32_t dw = n2 >> 2;
    for (uint32_t i = 0; i < dw; ++i) h2::wr<uint32_t>(o, i * 4u, 0x22222222u);
    for (uint32_t i = 0; i < (n2 & 3u); ++i) h2::wr<uint8_t>(o, dw * 4u + i, 0x22u);
    return p;
}

} // namespace h2::impl
