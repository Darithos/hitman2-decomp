// FUN_00429560 -- 0x00429560 -- geombuffer.cpp (module guess): take the next free 32-byte record from a free list of word indices.
// A virtual method (the table at 0x0063F598 holds it; no direct caller), census r1225 (no Ghidra function).
//
//   uint32_t __thiscall FUN_00429560(void* this);                   // plain RET, no stack argument; reads ECX first (this)
//
//   n = [this+0x59] ; if (n >= 0x1FE) return 0 ;                   // unsigned (JB)
//   rec = [this+0x51] + (word [[this+0x55] + n*2] << 5) ;           // the free-list entry n, scaled to 32-byte records
//   [this+0x59] = n + 1 ; byte [rec+0x1C] = 0 ; [rec+0x18] = 0 ; return rec ;
// The three fields of this are unaligned dwords (packed class). Stores in the original's order (counter, then the byte, then the dword: the
// record may overlap this).
// EAX AT THE RET: 0 on the full path, the record address otherwise (all 32 bits written on both paths).
// Verified in the function lab (tests/lab/FUN_00429560.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00429560(void* self, void* /*edx*/) {
    const uint32_t n = h2::rd<uint32_t>(self, 0x59);
    if (n >= 0x1FEu) return 0u;
    const uint32_t idx = h2::rd<uint16_t>(h2::rdp(self, 0x55), n * 2u);
    const uint32_t rec = (idx << 5) + h2::rd<uint32_t>(self, 0x51);
    h2::wr<uint32_t>(self, 0x59, n + 1u);
    void* r = reinterpret_cast<void*>(static_cast<uintptr_t>(rec));
    h2::wr<uint8_t>(r, 0x1C, 0u);
    h2::wr<uint32_t>(r, 0x18, 0u);
    return rec;
}

} // namespace h2::impl
