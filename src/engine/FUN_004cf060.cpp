// FUN_004cf060 -- 0x004CF060 (doors.cpp) -- releases the two objects at this+0x1FF / this+0x203 and re-creates them from the id fields according to the mode word this[0x1F7].
//
//   uint32_t __thiscall FUN_004cf060(void* this);   // RET 0 (plain RET, no stack argument; ECX = this read first); EAX = see below
//
//   0x00592AF0(this[0x1FF]);  0x00592AF0(this[0x203]);                // __stdcall (RET 4, no ECX use), result ignored
//   v = this[0x1F7];
//   v == 0 : this[0x1FF] = r = 0x004CF790(this, this[0x1DF]);   return r;                                    // 0x004CF790: __thiscall, one stack arg, RET 4
//   v == 1 : this[0x1FF] = 0x004CF790(this, this[0x1DF]);  this[0x203] = r = 0x004CF790(this, this[0x1EF]);  return r;
//   else   : return v - 1;                                          // `sub eax,0 ; jz ; dec eax ; jnz` leaves EAX = v - 1 at the ret
//   Callee-EAX: 0x004CF790 writes all of EAX on every path (`mov eax,ebx` / `xor eax,eax`); 0x00592AF0's result is dead.
// Verified in tests/lab/FUN_004cf060.cpp. (this+0x1F7 etc. are unaligned fields read with 4-byte loads.)
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_004cf060(void* self, void* /*edx*/) {
    h2::callStd<uint32_t>(0x00592AF0, h2::rd<uint32_t>(self, 0x1FF));
    h2::callStd<uint32_t>(0x00592AF0, h2::rd<uint32_t>(self, 0x203));
    const uint32_t v = h2::rd<uint32_t>(self, 0x1F7);
    if (v == 0u) {
        const uint32_t r = h2::callThis<uint32_t>(0x004CF790, self, h2::rd<uint32_t>(self, 0x1DF));
        h2::wr<uint32_t>(self, 0x1FF, r);
        return r;
    }
    if (v == 1u) {
        h2::wr<uint32_t>(self, 0x1FF, h2::callThis<uint32_t>(0x004CF790, self, h2::rd<uint32_t>(self, 0x1DF)));
        const uint32_t r = h2::callThis<uint32_t>(0x004CF790, self, h2::rd<uint32_t>(self, 0x1EF));
        h2::wr<uint32_t>(self, 0x203, r);
        return r;
    }
    return v - 1u;
}

} // namespace h2::impl
