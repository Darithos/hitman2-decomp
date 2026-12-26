// ZBoid vtable slot 213 -- 0x004F65C0 -- replace the stored value at +0x209, keeping the count (+0x1C9) and the running total (+0x1CD) consistent.
//
//   uint32_t __thiscall ZBoid_vf213(ZBoid* this, uint32_t a1);               // RET 4; EAX = the OLD value of +0x209 (callers use it)
//
// old = this->+0x209.  a1 != 0: if old == 0 then ++count else total -= old;  total += a1;  this->+0x209 = a1.
//                      a1 == 0: if old != 0 then --count, total -= old;  this->+0x209 = 0.
// return old;     // MOV EAX,[ECX+0x209] sits right after the argument test and no path writes EAX again (ESI/EDX carry the other values)
// (It was `void` until 2026-10-11: the original leaves the previous stored value in EAX on every path.)
// Verified in the function lab (tests/lab/ZBoid_vf213.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZBoid_vf213(void* self, void* /*edx*/, uint32_t a1) {
    const uint32_t old = rd<uint32_t>(self, 0x209);
    if (a1 != 0) {
        if (old == 0) wr<uint32_t>(self, 0x1C9, rd<uint32_t>(self, 0x1C9) + 1);
        else wr<uint32_t>(self, 0x1CD, rd<uint32_t>(self, 0x1CD) - old);
        wr<uint32_t>(self, 0x1CD, rd<uint32_t>(self, 0x1CD) + a1);
        wr<uint32_t>(self, 0x209, a1);
    } else {
        if (old != 0) {
            wr<uint32_t>(self, 0x1C9, rd<uint32_t>(self, 0x1C9) - 1);
            wr<uint32_t>(self, 0x1CD, rd<uint32_t>(self, 0x1CD) - old);
        }
        wr<uint32_t>(self, 0x209, 0);
    }
    return old;
}

} // namespace h2::impl
