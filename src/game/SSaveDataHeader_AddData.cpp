// SSaveDataHeader_AddData -- 0x0042AB20 -- savegame.cpp: write `count` bytes from `src` into a chain of 0x1388-byte save-data chunks, starting at byte offset `pos`, allocating missing chunks.
//
//   uint32_t __thiscall SSaveDataHeader_AddData(void* this, uint32_t pos, const uint8_t* src, uint32_t count);   // RET 0xC (convention from the asm: ECX = this read first, three stack
//                                                                                                                  // arguments: pos = [esp+4], src, count)
//
//   chunk layout: [+0] = next chunk (0 = none yet), [+4] = the owner passed to the allocator, data at +8 .. +0x1390 (0x1388 bytes).
//   for (;;) {
//       if (pos >= 0x1388) {                                              // skip whole chunks (unsigned `jc`)
//           if ([chunk] == 0) NewChunk(chunk) ;  chunk = [chunk] ;  pos -= 0x1388 ;  continue ;
//       }
//       room = 0x1388 - pos ; dst = chunk + pos + 8 ;
//       if (count <= room) { copy count bytes src -> dst ; return count ; }          // unsigned `jbe`; EAX = count (the remaining count) in full
//       copy room bytes ; src += room ; count -= room ; pos = 0 ;
//       if ([chunk] == 0) NewChunk(chunk) ;  chunk = [chunk] ;
//   }
//   NewChunk(chunk): c = 0x0042AC70(this = [chunk+4], 0x1390) ;  (thiscall, RET 4: allocator, returns the chunk or 0)   [chunk] = c ;  0x0042C120(ecx = c, edx = [chunk+4]) ;
//                    (a register-convention helper: ECX = the new chunk, EDX read by `push edx`, plain RET; its result is not used) -- [chunk+4] is RE-READ after the allocation.
//
// The copy is `rep movsd` (count/4 dwords) then `rep movsb` (count & 3 bytes), forward. EAX at the RET is the last remaining count; the allocator / helper results do not reach EAX (callee-EAX
// rule: not applicable). Padding inside the size: pad 0042AB2A(6 bytes, `lea ebx,[ebx]`, executed once), not reproduced.
// Verified in the function lab (tests/lab/SSaveDataHeader_AddData.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline void* SD_P(uint32_t a) { return reinterpret_cast<void*>(static_cast<uintptr_t>(a)); }
inline void SD_Copy(uint8_t* d, const uint8_t* s, uint32_t n) {                // rep movsd + rep movsb, forward
    for (uint32_t i = 0; i < (n >> 2); ++i) h2::wr<uint32_t>(d, i * 4u, h2::rd<uint32_t>(s, i * 4u));
    for (uint32_t i = 0; i < (n & 3u); ++i) d[(n & ~3u) + i] = s[(n & ~3u) + i];
}
inline void SD_NewChunk(void* chunk) {
    const uint32_t c = h2::callThis<uint32_t>(0x0042AC70, h2::rdp(chunk, 4), 0x1390u);
    h2::wr<uint32_t>(chunk, 0, c);
    reinterpret_cast<uint32_t(__fastcall*)(uint32_t, uint32_t)>(h2::resolveCall(0x0042C120))(c, h2::rd<uint32_t>(chunk, 4));
}
} // namespace

uint32_t __fastcall SSaveDataHeader_AddData(void* self, void* /*edx*/, uint32_t pos, const uint8_t* src, uint32_t count) {
    void* chunk = self;
    for (;;) {
        if (pos >= 0x1388u) {
            if (h2::rd<uint32_t>(chunk, 0) == 0u) SD_NewChunk(chunk);
            chunk = h2::rdp(chunk, 0);
            pos -= 0x1388u;
            continue;
        }
        const uint32_t room = 0x1388u - pos;
        uint8_t* dst = static_cast<uint8_t*>(chunk) + pos + 8u;
        if (count <= room) {
            SD_Copy(dst, src, count);
            return count;
        }
        SD_Copy(dst, src, room);
        src += room;
        count -= room;
        pos = 0u;
        if (h2::rd<uint32_t>(chunk, 0) == 0u) SD_NewChunk(chunk);
        chunk = h2::rdp(chunk, 0);
    }
}

} // namespace h2::impl
