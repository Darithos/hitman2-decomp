
// FUN_0059eea0 -- 0x0059EEA0 -- timeslicing.h: snaps a 3-word vector to a grid. The helper 0x0059FA30 (thiscall, ECX = this passed through UNCHANGED from the caller, 2 stack arguments:
// a pointer to a 12-byte local (three dwords) and a2; RET 8) fills the three dwords d0,d1,d2. Then every word w_i of the vector v (a1, three 16-bit words) is replaced by
// the low 16 bits of ((int)w_i / d_i) * d_i (signed 32-bit idiv of the zero-extended word, then imul): the grid step d_i is read from the local after the helper returned.
// A zero step faults (#DE) in the original too; the lab never drives it.
//
//   uint32_t __thiscall FUN_0059eea0(void* this, void* v, uint32_t a2);   // RET 8; ECX = this is not read here, it is handed to 0x0059FA30
//   EAX AT THE RET: the last imul (low 32 bits of (w2 / d2) * d2); the word stored is its low half.
// Convention: ECX never written before the call -> this passes through (callee reads ECX first); RET 8; no direct caller checked.
// R2: the local is 12 bytes (sub esp,0xC), the helper may write all of it.
// Verified in the function lab (tests/lab/FUN_0059eea0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0059eea0(void* self, void* /*edx*/, void* v, uint32_t a2) {
    uint32_t d[3];
    h2::callThis<uint32_t>(0x0059FA30, self, static_cast<void*>(d), a2);
    uint32_t r = 0;
    for (unsigned i = 0; i < 3; ++i) {
        const int32_t w = static_cast<int32_t>(h2::rd<uint16_t>(v, 2 * i));
        const int32_t step = static_cast<int32_t>(d[i]);
        r = static_cast<uint32_t>((w / step) * step);
        h2::wr<uint16_t>(v, 2 * i, static_cast<uint16_t>(r));
    }
    return r;
}

} // namespace h2::impl
