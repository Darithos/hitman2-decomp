// FUN_005afbb0 -- 0x005AFBB0 -- constructor of the class with vtable 0x0065F1C0 (a block list, base vtable 0x0063B530): (blockSize, extra).
//
//   void* __thiscall FUN_005afbb0(void* this, int32_t blockSize, int32_t extra);       // RET 8; EAX = this (`mov eax,ecx` first, never rewritten), all of EAX; callers: 0x0041E393, 0x004037A9 ...
//
//   n = blockSize < 1 ? 1 : blockSize ;                  // `cmp ecx,1 ; jge` SIGNED
//   e = extra + 1 ;
//   [this]      = 0x0063B530 ;                           // base vtable first (stored BEFORE the clamp, as in the original), the final vtable at the end
//   [this+0x10] = e * n ;                                // `imul` low 32 bits
//   [this+0x14] = 0 ; [this+4] = 0 ; [this+8] = 0 ;
//   [this+0x18] = e ; [this+0x0C] = n ;
//   [this] = 0x0065F1C0 ;
//   return this ;
//
// Verified in the function lab (tests/lab/FUN_005afbb0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

void* __fastcall FUN_005afbb0(void* self, void* /*edx*/, int32_t blockSize, int32_t extra) {
    h2::wr<uint32_t>(self, 0, 0x0063B530u);
    const int32_t n = blockSize < 1 ? 1 : blockSize;
    const int32_t e = static_cast<int32_t>(static_cast<uint32_t>(extra) + 1u);
    h2::wr<uint32_t>(self, 0x10, static_cast<uint32_t>(e) * static_cast<uint32_t>(n));
    h2::wr<uint32_t>(self, 0x14, 0u);
    h2::wr<uint32_t>(self, 0x04, 0u);
    h2::wr<uint32_t>(self, 0x08, 0u);
    h2::wr<uint32_t>(self, 0x18, static_cast<uint32_t>(e));
    h2::wr<uint32_t>(self, 0x0C, static_cast<uint32_t>(n));
    h2::wr<uint32_t>(self, 0, 0x0065F1C0u);
    return self;
}

} // namespace h2::impl
