// FUN_00594700 -- 0x00594700 -- undercarriagecar.cpp: advance the two wheel cursors of an undercarriage and refresh every wheel record.
//
//   uint32_t __thiscall FUN_00594700(void* this);     // plain RET, no stack argument; EAX = the last value read from [this+0x8C] (the loop condition's `mov eax,[esi+0x8c]`)
//
//   n1 = [this+0x88];                                           // ECX, kept for the first `test ecx,ecx ; jle`
//   [this+0x40] = ([this+0x40] + 1) % n1;                       // idiv (signed remainder; the CPU traps on a zero divisor / INT_MIN % -1, as the original does)
//   [this+0x44] = ([this+0x44] + 1) % [this+0x8C];
//   if (n1 > 0) { i = 0; do { 0x00598080(this+0xAC+i*0x133, [this+0x68], 1, [this+0x64]); ++i; } while (i < [this+0x88]); }   // signed; both fields re-read each iteration
//   n2 = [this+0x8C];
//   if (n2 > 0) { i = 0; do { 0x00598080(this+0x578+i*0x133, [this+0x68], 1, [this+0x64]); ++i; } while (i < [this+0x8C]); }
//
// 0x00598080 is __thiscall with three stack arguments (RET 12): the pushes are [this+0x64], 1, [this+0x68], so the C order is ([this+0x68], 1, [this+0x64]). Its result is ignored.
// pad 0x0059472F(1 byte `nop`, executed in the original): alignment filler inside the size, not reproduced here (skipped).
// Convention from the asm: `mov esi,ecx` (ECX = this), no stack argument, plain RET. Verified in the function lab (tests/lab/FUN_00594700.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00594700(void* self, void* /*edx*/) {
    uint8_t* const p = static_cast<uint8_t*>(self);
    const int32_t n1 = h2::rd<int32_t>(self, 0x88);
    const int32_t a = static_cast<int32_t>(h2::rd<uint32_t>(self, 0x40) + 1u);
    const int32_t b = static_cast<int32_t>(h2::rd<uint32_t>(self, 0x44) + 1u);
    h2::wr<int32_t>(self, 0x40, a % n1);
    h2::wr<int32_t>(self, 0x44, b % h2::rd<int32_t>(self, 0x8C));
    if (n1 > 0) {
        int32_t i = 0;
        do {
            const uint32_t x = h2::rd<uint32_t>(self, 0x64);
            const uint32_t y = h2::rd<uint32_t>(self, 0x68);
            h2::callThis<uint32_t>(0x00598080, p + 0xAC + i * 0x133, y, 1u, x);
            ++i;
        } while (i < h2::rd<int32_t>(self, 0x88));
    }
    int32_t n2 = h2::rd<int32_t>(self, 0x8C);
    if (n2 > 0) {
        int32_t i = 0;
        do {
            const uint32_t x = h2::rd<uint32_t>(self, 0x64);
            const uint32_t y = h2::rd<uint32_t>(self, 0x68);
            h2::callThis<uint32_t>(0x00598080, p + 0x578 + i * 0x133, y, 1u, x);
            ++i;
            n2 = h2::rd<int32_t>(self, 0x8C);
        } while (i < n2);
    }
    return static_cast<uint32_t>(n2);
}

} // namespace h2::impl
