// ZBoid vtable slot 212 -- 0x004F6550 -- replace the stored value at +0x201 (and its companion at +0x205), keeping a count (+0x1C9) and a running
// total (+0x1CD) consistent.
//
//   uint32_t __thiscall ZBoid_vf212(ZBoid* this, uint32_t a1, uint32_t a2);      // RET 8
//
// old = this->+0x201.
//   a2 != 0: if old == 0 then ++count else total -= old;  total += a2;  this->+0x201 = a2;  this->+0x205 = a1.
//   a2 == 0: if old != 0 then --count, total -= old;  this->+0x201 = 0.
// EAX: a2 != 0 -> a1 (the last value loaded into EAX is the 1st stack argument, stored to +0x205); a2 == 0 -> old (EAX still holds the dword loaded
// from +0x201 at entry, also when it is 0). Callers use it.
// Verified in the function lab (tests/lab/ZBoid_vf212.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZBoid_vf212(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    const uint32_t old = rd<uint32_t>(self, 0x201);
    if (a2 != 0) {
        if (old == 0) wr<uint32_t>(self, 0x1C9, rd<uint32_t>(self, 0x1C9) + 1);
        else wr<uint32_t>(self, 0x1CD, rd<uint32_t>(self, 0x1CD) - old);
        wr<uint32_t>(self, 0x1CD, rd<uint32_t>(self, 0x1CD) + a2);
        wr<uint32_t>(self, 0x201, a2);
        wr<uint32_t>(self, 0x205, a1);
        return a1;
    }
    if (old != 0) {
        wr<uint32_t>(self, 0x1C9, rd<uint32_t>(self, 0x1C9) - 1);
        wr<uint32_t>(self, 0x1CD, rd<uint32_t>(self, 0x1CD) - old);
    }
    wr<uint32_t>(self, 0x201, 0);
    return old;
}

} // namespace h2::impl
