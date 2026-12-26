// FUN_005ca300 -- 0x005CA300 -- zanimfile.cpp: search a name table of an animation file for the entry whose string matches a pattern (wildcard match 0x005B2020).
//
//   void* __thiscall FUN_005ca300(void* this, void* a1, const char* a2);      // RET 8; EAX = the matching entry's data pointer (ESI) or 0 (`xor eax,eax`)
//
// tbl = *(uint32_t*)(a1 + 0x80) + this[0x0C];  count = tbl[0];             // the table header; entry offsets follow at tbl[1..count]
// if (count == 0) return 0;
// for (i = 0, p = tbl + 4; ; ) {
//     e = this[0x0C];  off = *(uint32_t*)p;  s = *(uint32_t*)(off + e);  entry = off + e;     // first dword of the entry at (off + this[0x0C])
//     if (match(s + this[0x08] + 1, a2)) return entry;                       // 0x005B2020: register convention, ECX = string, EDX = pattern, plain RET (ESI is kept by the callee)
//     ++i; p += 4; if (i == tbl[0] /* re-read */) return 0;
// }
// 0x005B2020 is entered with ECX / EDX set by the caller and never touches the stack arguments; its result is only tested for non-zero here.
// Verified in the function lab (tests/lab/FUN_005ca300.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005ca300(void* self, void* /*edx*/, void* a1, uint32_t a2) {
    const uint32_t tbl = h2::rd<uint32_t>(a1, 0x80) + h2::rd<uint32_t>(self, 0x0C);
    if (h2::rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(tbl)), 0) == 0u) return 0u;
    uint32_t p = tbl + 4u;
    uint32_t i = 0;
    for (;;) {
        const uint32_t e = h2::rd<uint32_t>(self, 0x0C);
        const uint32_t off = h2::rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(p)), 0);
        const uint32_t s = h2::rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(off + e)), 0);
        const uint32_t entry = off + e;
        const uint32_t str = s + h2::rd<uint32_t>(self, 0x08) + 1u;
        // 0x005B2020: ECX = string, EDX = pattern, plain RET (no stack arguments)
        if (reinterpret_cast<uint32_t(__fastcall*)(uint32_t, uint32_t)>(h2::resolveCall(0x005B2020))(str, a2) == 0u) return entry;
        ++i;
        p += 4u;
        if (i == h2::rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(tbl)), 0)) return 0u;
    }
}

} // namespace h2::impl
