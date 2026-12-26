// ZBoid vtable slot 215 -- 0x004F64C0 -- replace the stored amount at +0x1E9 (with four companion dwords), keeping the count (+0x1C9) and the running
// total (+0x1CD) consistent.
//
//   uint32_t __thiscall ZBoid_vf215(ZBoid* this, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t amount);   // RET 0x14
//
// old = this->+0x1E9.  amount != 0: if old == 0 then ++count else total -= old;  total += amount;  +0x1E9 = amount;  +0x1F5 = a2;  +0x1F1 = a1;
//                      +0x1FD = a3;  +0x1F9 = a4.   amount == 0: if old != 0 then --count, total -= old;  +0x1E9 = 0.
// EAX: amount != 0 -> a3 (the last value loaded into EAX is the 3rd stack argument, stored to +0x1FD); amount == 0 -> old (EAX still holds the
// dword loaded from +0x1E9 at entry, also when it is 0). Callers use it.
// Verified in the function lab (tests/lab/ZBoid_vf215.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZBoid_vf215(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t amount) {
    const uint32_t old = rd<uint32_t>(self, 0x1E9);
    if (amount != 0) {
        if (old == 0) wr<uint32_t>(self, 0x1C9, rd<uint32_t>(self, 0x1C9) + 1);
        else wr<uint32_t>(self, 0x1CD, rd<uint32_t>(self, 0x1CD) - old);
        wr<uint32_t>(self, 0x1CD, rd<uint32_t>(self, 0x1CD) + amount);
        wr<uint32_t>(self, 0x1E9, amount);
        wr<uint32_t>(self, 0x1F5, a2);
        wr<uint32_t>(self, 0x1F1, a1);
        wr<uint32_t>(self, 0x1FD, a3);
        wr<uint32_t>(self, 0x1F9, a4);
        return a3;
    }
    if (old != 0) {
        wr<uint32_t>(self, 0x1C9, rd<uint32_t>(self, 0x1C9) - 1);
        wr<uint32_t>(self, 0x1CD, rd<uint32_t>(self, 0x1CD) - old);
    }
    wr<uint32_t>(self, 0x1E9, 0);
    return old;
}

} // namespace h2::impl
