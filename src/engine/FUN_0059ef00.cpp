// FUN_0059ef00 -- 0x0059EF00 -- timeslicing.h: test whether a link word of an entry in one of two record tables (by level) equals 0xFFFF.
//
//   uint32_t __thiscall FUN_0059ef00(void* this, uint32_t a0 /*unused*/, uint32_t idx16, uint32_t level);     // RET 0xC; EAX is NOT a clean 0/1: see below
//
//   n = [this+0x37];  idx = (uint16_t)idx16
//   level == n      : A = [this+0x59]; w = u16 [A + idx*12 + 2]                                       // eax before the load = idx*3
//   level == n - 1  : A = [this+0x59]; j = u16 [A + idx*12 + 4]; B = [this+0x53]; w = u16 [B + j*22 + 2]   // eax before the load = B
//   otherwise       : B = [this+0x53]; j = u16 [B + idx*22 + 4]; w = u16 [B + j*22 + 2]                    // eax before the load = j*22
//   result: ECX = (w == 0xFFFF); `mov ax,[..]` writes only AX and `mov al,cl` only AL, so the high 16 bits of EAX are those of the value EAX held before the word load, and bits 8..15
//   are the high byte of the loaded word: EAX = (eaxBefore & 0xFFFF0000) | (w & 0xFF00) | (w == 0xFFFF). Reproduced in full (the lab compares all 32 bits).
//   The first stack argument (a0) is never read. Records are packed (odd table pointers offsets).
//
// Verified in the function lab (tests/lab/FUN_0059ef00.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_0059ef00(void* self, void* /*edx*/, uint32_t /*a0*/, uint32_t idx16, uint32_t level) {
    const uint32_t n = h2::rd<uint32_t>(self, 0x37);
    uint32_t eaxBefore;
    uint32_t w;
    const uint32_t idx = idx16 & 0xFFFFu;
    if (level == n) {
        const uint32_t e = idx * 3u;
        const uint8_t* a = static_cast<const uint8_t*>(h2::rdp(self, 0x59));
        eaxBefore = e;
        w = h2::rd<uint16_t>(a, e * 4u + 2u);
    } else if (level == n - 1u) {
        const uint8_t* a = static_cast<const uint8_t*>(h2::rdp(self, 0x59));
        const uint32_t j = h2::rd<uint16_t>(a, idx * 3u * 4u + 4u);
        const uint32_t b = h2::rd<uint32_t>(self, 0x53);
        eaxBefore = b;
        w = h2::rd<uint16_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(b)), j * 0x16u + 2u);
    } else {
        const uint32_t b = h2::rd<uint32_t>(self, 0x53);
        const void* bp = reinterpret_cast<const void*>(static_cast<uintptr_t>(b));
        const uint32_t j = h2::rd<uint16_t>(bp, idx * 0x16u + 4u);
        eaxBefore = j * 0x16u;
        w = h2::rd<uint16_t>(bp, eaxBefore + 2u);
    }
    return (eaxBefore & 0xFFFF0000u) | (w & 0xFF00u) | (w == 0xFFFFu ? 1u : 0u);
}

} // namespace h2::impl
