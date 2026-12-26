// FUN_0059c460 -- 0x0059C460 -- timeslicing.h: compute three shift-derived step values and a position class from a level counter of an object that this points at.
//
//   void* __thiscall FUN_0059c460(void* this);     // plain RET, no stack argument; EAX = this (`mov eax,ecx` first; nothing writes EAX afterwards)
//
//   n = [[this]+0x37]; m = [this+0x12]; d = n - m;                              // odd offsets: packed class
//   if (d != 0) { cl = d-1; [this+0x21] = [this+0x25] = 8 << (cl&31); [this+0x29] = 1 << (cl&31); }
//   else        { [this+0x21] = [this+0x25] = [this+0x29] = 1; }
//   n = [[this]+0x37] (re-read); m = [this+0x12] (re-read);
//   if (m == n)      [this+0x20] = 3;
//   if (m == n-1)    [this+0x20] = 2;
//   if (!(m > n-2))  [this+0x20] = 1;             // signed compare (jg)
//
// The shift count is masked to 5 bits like the x86 `shl edx,cl`. Verified in the function lab (tests/lab/FUN_0059c460.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_0059c460(void* self, void* /*edx*/) {
    const uint32_t d = h2::rd<uint32_t>(h2::rdp(self, 0), 0x37) - h2::rd<uint32_t>(self, 0x12);
    if (d != 0u) {
        const uint32_t cl = (d - 1u) & 31u;
        const uint32_t v = 8u << cl;
        h2::wr<uint32_t>(self, 0x21, v);
        h2::wr<uint32_t>(self, 0x25, v);
        h2::wr<uint32_t>(self, 0x29, 1u << cl);
    } else {
        h2::wr<uint32_t>(self, 0x21, 1u);
        h2::wr<uint32_t>(self, 0x25, 1u);
        h2::wr<uint32_t>(self, 0x29, 1u);
    }
    const int32_t n = h2::rd<int32_t>(h2::rdp(self, 0), 0x37);
    const int32_t m = h2::rd<int32_t>(self, 0x12);
    if (m == n) h2::wr<uint8_t>(self, 0x20, 3);
    if (m == n - 1) h2::wr<uint8_t>(self, 0x20, 2);
    if (!(m > n - 2)) h2::wr<uint8_t>(self, 0x20, 1);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
