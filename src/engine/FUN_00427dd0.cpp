// FUN_00427dd0 -- 0x00427DD0 -- geombuffer.cpp: build a "live blocks" bitmap for a pool of 0x70-byte blocks and release (clear + hand to the resource manager) every block that is flagged in it.
//
//   uint32_t __thiscall FUN_00427dd0(void* this);   // plain RET, no stack arguments; EAX = a leftover of the last callee / pointer computation (reproduced, see below)
//
//   pool = [this+0x14];  x = 0x005AE000(pool) (= [pool+0xC], a byte size);  n = x / 0x70 (the `mul 0x24924925` magic = /7, then `shr 4` more: the block count);  bytes = (n + 7) >> 3;
//   bits = 0x004DFA10(bytes) (__cdecl, 1 argument: the allocator);  fill `bits` with 0xFF (`rep stosd` + `rep stosb`);  if (n & 7) bits[bytes-1] = (1 << (n & 7)) - 1;
//   0x004261F0(this, bits) (__thiscall, 1 argument, RET 4; the bitmap is an output: it may clear bits);   eax = 0x00472240(pool) (`mov eax,[ecx+4]`: the first block address)
//   for i in 0 .. bytes-1 (only when bytes != 0):  m = bits[i];  if (m != 0) {
//        blk = 0x00472240([this+0x14]) + i * 0x380;                         // 8 blocks of 0x70 bytes per bitmap byte
//        for (j = 0; j < 8; ++j, blk += 0x70) if (m & (1 << j)) {
//            bits[i >> 3] &= ~(1 << j);                                     // sic: the ORIGINAL indexes the byte with i >> 3 (not i); kept exactly
//            eax = &bits[i >> 3];
//            if (!([blk+0x3C] & 0x0C000000)) { eax = 0x005BA620(blk) (__thiscall, no args); eax = 0x005BDA30(blk) (__cdecl, 1 argument); }
//        } }
//   (m is the byte read once per outer pass: bits cleared inside do not change which j are visited.)
// EAX at the RET: eax = 0 when the last byte is 0 (MOVZX), else the value left by the last visited block (the pointer `bits + (i >> 3)` or the result of 0x005BDA30), or 0x00472240's result when bytes == 0.
// The callees 0x00472240 / 0x005AE000 (a one-instruction getter each) are called for real; 0x005BA620 writes EAX before its first read of it (no preload), 0x005BDA30 loads EAX from its argument first.
// pad: none. The `rep stos` pair is written as the plain loop (the same bytes, all 0xFF); the last-byte mask uses the flags of `and bl,7`. The divide by 0x70 equals the original's magic multiply (checked by the test over random sizes).
// Verified in the function lab (tests/lab/FUN_00427dd0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00427dd0(void* self, void* /*edx*/) {
    const uint32_t x = h2::callThis<uint32_t>(0x005AE000, h2::rdp(self, 0x14));
    const uint32_t n = x / 0x70u;                                              // number of 0x70-byte blocks (`mul 0x24924925` = /7, then >> 4)
    const uint32_t bytes = (n + 7u) >> 3;
    uint8_t* const bits = h2::callCdecl<uint8_t*>(0x004DFA10, bytes);
    for (uint32_t k = 0; k < bytes; ++k) bits[k] = 0xFFu;                    // rep stosd + rep stosb
    if ((n & 7u) != 0) bits[bytes - 1] = static_cast<uint8_t>((1u << (n & 7u)) - 1u);
    h2::callThis<uint32_t>(0x004261F0, self, bits);
    uint32_t eax = h2::callThis<uint32_t>(0x00472240, h2::rdp(self, 0x14));
    uint32_t accum = 0;
    for (uint32_t i = 0; bytes != 0 && i != bytes; ++i, accum += 0x380u) {
        const uint32_t m = bits[i];
        eax = m;
        if (m == 0) continue;
        uint8_t* blk = h2::callThis<uint8_t*>(0x00472240, h2::rdp(self, 0x14)) + accum;
        eax = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(blk) - accum);                      // eax = the pool's first block (the call result)
        for (uint32_t bit = 1; bit <= 0x80u; bit <<= 1, blk += 0x70) {
            if ((m & bit) == 0) continue;
            bits[i >> 3] = static_cast<uint8_t>(bits[i >> 3] & ~bit);
            eax = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(bits + (i >> 3)));
            if ((h2::rd<uint32_t>(blk, 0x3C) & 0x0C000000u) == 0) {
                eax = h2::callThis<uint32_t>(0x005BA620, blk);
                eax = h2::callCdecl<uint32_t>(0x005BDA30, blk);
            }
        }
    }
    return eax;
}

} // namespace h2::impl
