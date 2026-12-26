// FUN_00428d00 -- 0x00428D00 -- geombuffer.cpp: clear two counts of this and duplicate two blocks of a source record into freshly allocated memory.
//
//   uint32_t __thiscall FUN_00428d00(void* this, uint8_t* src);   // RET 4 (convention from the asm: ECX read first, one stack argument)
//
//   [this+0x48] = 0 ; [this+0x4C] = 0 ;
//   o1 = [src+0x20] ; o2 = [src+0x24] ;                       // offsets relative to src, both read before the first call
//   if (o1 != 0) { n = [src+o1] ; size = n * 12 ; p = operator new(size) ;   // 0x004DFA10, cdecl, one argument (RET 0, caller `add esp,4`), no ECX
//                  [this+0x48] = n ; [this+0x40] = p ; copy size bytes from src+o1+4 to p ; }       // rep movsd (size/4 dwords) then rep movsb (size&3 bytes; 0 here)
//   if (o2 != 0) { n = [src+o2] ; size = n * 8 ;  p = operator new(size) ;
//                  [this+0x44] = p ; [this+0x4C] = n ; copy size bytes from src+o2+4 to p ; }
//   return size of the last block copied (EAX = ecx = byte count: n*12 / n*8), 0 when both offsets are 0.
//
// EAX at the RET: `mov eax,ecx` (the byte count) after each block; with no block it stays [src+0x20] = 0 (the `cmp eax,edx / jz` takes the branch only when it is 0). Note the second block is
// entered when [src+0x24] != 0 whatever the first did (ECX is reloaded from the saved value). The allocator result is only used as a pointer (callee-EAX does not apply).
// Verified in the function lab (tests/lab/FUN_00428d00.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline void FD00_Copy(uint32_t dst, const uint8_t* src, uint32_t size) {        // rep movsd + rep movsb, forward
    uint8_t* d = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(dst));
    for (uint32_t i = 0; i < (size >> 2); ++i) h2::wr<uint32_t>(d, i * 4u, h2::rd<uint32_t>(src, i * 4u));
    for (uint32_t i = 0; i < (size & 3u); ++i) d[(size & ~3u) + i] = src[(size & ~3u) + i];
}
} // namespace

uint32_t __fastcall FUN_00428d00(void* self, void* /*edx*/, uint8_t* src) {
    h2::wr<uint32_t>(self, 0x48, 0u);
    h2::wr<uint32_t>(self, 0x4C, 0u);
    const uint32_t o1 = h2::rd<uint32_t>(src, 0x20);
    const uint32_t o2 = h2::rd<uint32_t>(src, 0x24);
    uint32_t eax = o1;
    if (o1 != 0u) {
        const uint32_t n = h2::rd<uint32_t>(src, o1);
        const uint32_t size = n * 12u;
        const uint32_t p = h2::callCdecl<uint32_t>(0x004DFA10, size);
        h2::wr<uint32_t>(self, 0x48, n);
        h2::wr<uint32_t>(self, 0x40, p);
        FD00_Copy(p, src + o1 + 4u, size);
        eax = size;
    }
    if (o2 != 0u) {
        const uint32_t n = h2::rd<uint32_t>(src, o2);
        const uint32_t size = n * 8u;
        const uint32_t p = h2::callCdecl<uint32_t>(0x004DFA10, size);
        h2::wr<uint32_t>(self, 0x44, p);
        h2::wr<uint32_t>(self, 0x4C, n);
        FD00_Copy(p, src + o2 + 4u, size);
        eax = size;
    }
    return eax;
}

} // namespace h2::impl
