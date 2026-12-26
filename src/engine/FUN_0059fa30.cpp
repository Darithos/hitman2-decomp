// FUN_0059fa30 -- 0x0059FA30 -- like FUN_0059ebb0 but the level to subtract is a stack argument (timeslicing.h).
//
//   uint32_t __thiscall FUN_0059fa30(void* this, uint32_t* out /*3 dwords*/, uint32_t level);      // RET 8
//
//   d = [this+0x37] - level ;
//   if (d == 0) { out[0] = out[1] = out[2] = 1 ; return out ; }          // EAX = out (`mov eax,[esp+4]`)
//   cl = (d - 1) & 0xFF ; out[0] = out[1] = 8 << (cl & 31) ; out[2] = 1 << (cl & 31) ; return 1 << (cl & 31) ;     // EAX = the last SHL result
// EAX is written in full on both paths.
// Verified in the function lab (tests/lab/FUN_0059fa30.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_0059fa30(void* self, void* /*edx*/, void* out, uint32_t level) {
    const uint32_t d = h2::rd<uint32_t>(self, 0x37) - level;
    if (d == 0) {
        h2::wr<uint32_t>(out, 0, 1u);
        h2::wr<uint32_t>(out, 4, 1u);
        h2::wr<uint32_t>(out, 8, 1u);
        return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(out));
    }
    const unsigned cl = (d - 1u) & 0x1Fu;
    const uint32_t big = 8u << cl;
    h2::wr<uint32_t>(out, 0, big);
    h2::wr<uint32_t>(out, 4, big);
    const uint32_t one = 1u << cl;
    h2::wr<uint32_t>(out, 8, one);
    return one;
}

} // namespace h2::impl
