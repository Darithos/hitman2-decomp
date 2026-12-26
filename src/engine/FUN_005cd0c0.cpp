// FUN_005cd0c0 -- 0x005CD0C0 -- 16-byte aligned allocation (operator new[]-style): allocate size+16 bytes through the global allocator and return the 16-byte aligned address inside the block, with
// the raw block pointer stored in the dword just below it (FUN_005cd180 reads it back to free the block).
//
//   void* __cdecl FUN_005cd0c0(uint32_t size);       // plain RET, one stack argument, ECX never read; callers (0x005D09AA: `push edx ; call ; ... add esp,4`) pop it; EAX = the aligned pointer
//
//   a = [[0x006643CC]];                                // 0x006643CC (.rdata) holds the ADDRESS of the allocator global 0x006A8C58; the original reads that global once, before anything else
//   n = size + 0x10;
//   if (a != 0) p = a->vf1(n);                         // call [vt+4], one stack argument (the slot target 0x0041B310 ends in RET 4), ECX = a
//   else        p = 0x005A0D7B(n & 0x1FFFFFFF);       // CRT malloc: __cdecl, `push eax ; call ; ... add esp,4`
//   q = (p + 0x10) & ~0xF;
//   [q - 4] = p;                                       // stored on both paths (a null p is not special-cased: the original would write to 0x0C and crash)
//   return q;
//
// EAX is all of q (`mov eax,ecx` at both returns). Globals: 0x006A8C58 (read, a pointer; declared in the lab test as a pointer global).
// Verified in the function lab (tests/lab/FUN_005cd0c0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __cdecl FUN_005cd0c0(uint32_t size) {
    void* const alloc = h2::gp(h2::g<uint32_t>(0x006643CC));
    const uint32_t n = size + 0x10u;
    uint32_t p;
    if (alloc) p = h2::vcall<uint32_t>(alloc, 1, n);
    else p = h2::callCdecl<uint32_t>(0x005A0D7B, n & 0x1FFFFFFFu);
    const uint32_t q = (p + 0x10u) & 0xFFFFFFF0u;
    h2::wr<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(q - 4u)), 0, p);
    return q;
}

} // namespace h2::impl
