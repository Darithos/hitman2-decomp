// FUN_005eebb0 -- 0x005EEBB0 -- sound.cpp: look an entry up in a table of offsets: for the first `count` dwords of the table at base+a1 (base = [this+0x4A04]) test the string at base + [entry+4] (a string
// offset stored in the entry) against the pattern `a3` with the wildcard matcher 0x005B2020 and return the first entry (base + offset) for which the matcher returns 0, else 0.
//
//   uint32_t __thiscall FUN_005eebb0(void* this, uint32_t a1, uint32_t count, const char* pattern);     // RET 0xC (three stack arguments); ECX read (EBP = this)
//
//   base = [this+0x4A04] ; if (!base || !a1) return 0 ; tbl = base + a1 ;
//   for (i = 0; i < count (unsigned) ; ++i) { base = [this+0x4A04] (RE-READ) ; off = tbl[i] ; if (match(string = [off+base+4], pattern) == 0) return off + base ; }
//   return 0 ;
//   0x005B2020 is a true REGISTER convention: ECX = string, EDX = pattern (read first), no stack arguments, plain RET (the caller pushes nothing): called here as a __fastcall(ecx, edx).
//   Its result only decides the branch (EAX at our ret is ESI or 0, never the callee's EAX).
//
// EAX AT THE RET: 0 (xor eax,eax) or the entry pointer (mov eax,esi): full EAX, no callee-EAX issue. No virtual call.
// Verified in the function lab (tests/lab/FUN_005eebb0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005eebb0(void* self, void* /*edx*/, uint32_t a1, uint32_t count, uint32_t pattern) {
    uint32_t base = h2::rd<uint32_t>(self, 0x4A04);
    if (!base) return 0u;
    if (!a1) return 0u;
    const uint32_t tbl = base + a1;
    for (uint32_t i = 0; i < count; ++i) {
        base = h2::rd<uint32_t>(self, 0x4A04);
        const uint32_t off = h2::rd<uint32_t>((void*)(uintptr_t)tbl, i * 4u);
        const uint32_t ent = off + base;
        const uint32_t str = h2::rd<uint32_t>((void*)(uintptr_t)ent, 4) + base;      // `add ecx,eax`: the stored string offset is relative to base
        const uint32_t r = reinterpret_cast<uint32_t(__fastcall*)(uint32_t, uint32_t)>(h2::resolveCall(0x005B2020))(str, pattern);
        if (r == 0u) return ent;
    }
    return 0u;
}

} // namespace h2::impl
