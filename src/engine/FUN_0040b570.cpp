// FUN_0040b570 -- 0x0040B570 -- look an element up in the global table of 16-byte segment records at 0x006820C8 by its running index.
//
//   uint32_t __stdcall FUN_0040b570(int index);                   // RET 4, ECX is scratch (never read before written): a free __stdcall function; EAX = the dword found, or 0
//
//   Table (globals, entries of 16 bytes from 0x006820C8): +0 = pointer to the segment's element array (0 ends the table), +4 = the segment's element count.
//   if ([0x006820C8] == 0) return 0 ;
//   skipped = 0 ; k = 0 ;
//   for (;;) {
//       count = [0x006820CC + 16*k] ;
//       if (index - skipped < count)                 // signed (JL)
//           return [ [0x006820C8 + 16*k] + 12*(index - skipped) ] ;     // 12-byte elements: the first dword of element (index - skipped)
//       skipped += count ;
//       next = [0x006820D8 + 16*k] ;                  // the next record's pointer field ([eax+0xC] with eax = 0x006820CC + 16*k)
//       ++k ;
//       if (next == 0) return 0 ;
//   }
//
// Globals: the table 0x006820C8.. (read; the lab declares 6 records). The original has a 7-byte `lea esp,[esp]` filler at 0x0040B589 executed on the fall-through into the loop head
// (pad 0040B570@0040B589(7 bytes, executed): not reproduced here).
// Verified in the function lab (tests/lab/FUN_0040b570.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_0040b570(void* /*ecx*/, void* /*edx*/, int index) {
    if (h2::g<uint32_t>(0x006820C8) == 0u) return 0u;
    int skipped = 0;
    uint32_t cur = 0x006820CC;
    uint32_t k = 0;
    for (;;) {
        const int count = h2::g<int>(cur);
        if (index - skipped < count) {
            const uint32_t seg = h2::g<uint32_t>(0x006820C8 + (k << 4));
            const uint32_t idx = (uint32_t)(index - skipped);
            return h2::rd<uint32_t>((void*)(uintptr_t)(seg + idx * 12u), 0);
        }
        skipped += count;
        const uint32_t next = h2::g<uint32_t>(cur + 0xC);
        cur += 0x10;
        ++k;
        if (next == 0u) return 0u;
    }
}

} // namespace h2::impl
