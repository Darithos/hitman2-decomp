// ZGEOM vtable slot 27 -- 0x0043BC90 -- set the string pointer at this+4: keep the pointer when it already points into the engine's string pool, otherwise store a private copy (strdup).
//
//   uint32_t __thiscall ZGEOM_vf027(ZGEOM* this, const char* str);        // RET 4; EAX = see below
//
//   engine = [g_pSysInterface 0x006A8C64] + 0x98;                         // read, then RE-READ below (the call in between may change memory)
//   0x00422230(engine, [this+4]);                                         // ZEngineDataBase::DeleteCheck, __thiscall, RET 4, result ignored: releases the old string unless it is in the pool
//   buf = [ [g + 0x98] + 0x1C47 ];                                        // the pool base: a 32-bit field at an UNALIGNED offset, global and engine pointer re-read after the call
//   if (str >= buf && buf != 0 && str < buf + ([buf - 8] & 0x1FFFFFFF)) { // all unsigned; [buf-8] is the allocation header (size in the low 29 bits)
//       [this+4] = str;   return buf;                                     // EAX = buf (the last `mov eax,[eax+0x1c47]`; ECX was used for the end address)
//   }
//   n = strlen(str) + 1;                                                  // `repne scasb` from ECX = -1: n = ~(-1 - (len+1)) = len + 1
//   p = cdecl 0x004DFA10(n);   [this+4] = p;                              // allocator wrapper (plain RET, caller `add esp,4`)
//   copy str -> p byte by byte, INCLUDING the terminating NUL (do-while on the loaded byte);
//   return p & 0xFFFFFF00;                                                // EAX = p with AL replaced by the last loaded byte = the NUL, so AL = 0
//
// EAX AT THE RET (R1): pool path -> buf (a full dword load); copy path -> the allocator's result with its low byte cleared (the allocator 0x004DFA10 writes all of EAX: audit_callee_eax
// `leaky=False`; the DeleteCheck callee 0x00422230 is leaky but its result is dead: EAX is reloaded right after it).
// The string instructions are explicit forward loops through volatile pointers (strlen = SCASB with DF clear; the copy loop is the original's own byte loop, no `rep`).
// Not driven (cannot be, and the original would crash too): an allocator result of NULL (the first store faults; page 0 cannot be mapped), a string without a terminator, and a destination
// block overlapping the source string (a forward byte copy into its own source need not terminate). Unchecked by the lab: the real DeleteCheck (mocked, it frees memory), the real allocator.
// Globals: 0x006A8C64 (g_pSysInterface pointer, read twice, used unchecked; engine field +0x98 used unchecked).
// Verified in the function lab (tests/lab/ZGEOM_vf027.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGEOM_vf027(void* self, void* /*edx*/, const char* str) {
    const uint32_t cur = rd<uint32_t>(self, 4);
    const void* const engine1 = rdp(h2::gp(0x006A8C64), 0x98);
    h2::callThis<uint32_t>(0x00422230, engine1, cur);
    const void* const engine2 = rdp(h2::gp(0x006A8C64), 0x98);          // re-read after the call
    const uint32_t buf = rd<uint32_t>(engine2, 0x1C47);
    const uint32_t s = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(str));
    if (!(s < buf) && buf != 0u) {
        const uint32_t end = (rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(buf - 8u)), 0) & 0x1FFFFFFFu) + buf;
        if (s < end) {
            wr<uint32_t>(self, 4, s);
            return buf;
        }
    }
    uint32_t n = 0xFFFFFFFFu;                                           // repne scasb, DF clear
    {
        const volatile uint8_t* q = reinterpret_cast<const volatile uint8_t*>(str);
        for (;;) {
            if (n == 0u) break;
            const uint8_t b = *q++;
            --n;
            if (b == 0u) break;
        }
    }
    n = ~n;
    const uint32_t p = h2::callCdecl<uint32_t>(0x004DFA10, n);
    wr<uint32_t>(self, 4, p);
    const volatile uint8_t* src = reinterpret_cast<const volatile uint8_t*>(str);
    volatile uint8_t* dst = reinterpret_cast<volatile uint8_t*>(static_cast<uintptr_t>(p));
    uint8_t al;
    do {
        al = *src++;
        *dst++ = al;
    } while (al != 0u);
    return (p & 0xFFFFFF00u) | al;
}

} // namespace h2::impl
