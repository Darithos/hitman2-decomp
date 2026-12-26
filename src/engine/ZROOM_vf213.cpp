// ZROOM vtable slot 213 -- 0x0044F0E0 -- modify the flags dword at +0x9F: clear the bits in `clear`, then set the bits in `set`.
// 
//   uint32_t __thiscall ZROOM_vf213(ZROOM* this, uint32_t set, uint32_t clear);   // RET 8;  flags = (flags & ~clear) | set;  EAX = the NEW flags
//
// EAX AT THE RET: `MOV EAX,[ESP+8]; MOV EDX,[ECX+0x9F]; NOT EAX; AND EAX,EDX; OR EAX,[ESP+4]; MOV [ECX+0x9F],EAX; RET 8` -- the value just stored stays in EAX. It was `void` until
// 2026-10-11 (audit: eax=computed); callers may read it.
//
// Verified in the function lab (tests/lab/ZROOM_vf213.cpp, full EAX compared).
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZROOM_vf213(void* self, void* /*edx*/, uint32_t set, uint32_t clear) {
    const uint32_t flags = (rd<uint32_t>(self, 0x9F) & ~clear) | set;
    wr<uint32_t>(self, 0x9F, flags);
    return flags;                                     // EAX still holds the stored value
}

} // namespace h2::impl
