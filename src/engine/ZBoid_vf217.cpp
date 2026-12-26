// ZBoid vtable slot 217 -- 0x004F6680 -- replace the stored value at +0x211 (with a companion 3-dword record at +0x215), keeping the count (+0x1C9)
// and the running total (+0x1CD) consistent.
//
//   uint32_t __thiscall ZBoid_vf217(ZBoid* this, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4);   // RET 0x10
//
// old = this->+0x211.  a4 != 0: if old == 0 then ++count else total -= old;  +0x215 = a1, +0x219 = a2, +0x21D = a3;  total += a4;  +0x211 = a4.
//                      a4 == 0: if old != 0 then --count, total -= old;  +0x211 = 0.
// EAX: a4 != 0 -> a3 (the last value loaded into EAX is the 3rd stack argument, stored to +0x21D); a4 == 0 -> old (EAX still holds the dword loaded
// from +0x211 at entry, also when it is 0). Callers use it (18 call sites).
// Verified in the function lab (tests/lab/ZBoid_vf217.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZBoid_vf217(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4) {
    const uint32_t old = rd<uint32_t>(self, 0x211);
    if (a4 != 0) {
        if (old == 0) wr<uint32_t>(self, 0x1C9, rd<uint32_t>(self, 0x1C9) + 1);
        else wr<uint32_t>(self, 0x1CD, rd<uint32_t>(self, 0x1CD) - old);
        wr<uint32_t>(self, 0x215, a1);
        wr<uint32_t>(self, 0x219, a2);
        wr<uint32_t>(self, 0x21D, a3);
        wr<uint32_t>(self, 0x1CD, rd<uint32_t>(self, 0x1CD) + a4);
        wr<uint32_t>(self, 0x211, a4);
        return a3;
    }
    if (old != 0) {
        wr<uint32_t>(self, 0x1C9, rd<uint32_t>(self, 0x1C9) - 1);
        wr<uint32_t>(self, 0x1CD, rd<uint32_t>(self, 0x1CD) - old);
    }
    wr<uint32_t>(self, 0x211, 0);
    return old;
}

} // namespace h2::impl
