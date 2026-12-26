// ZWINOBJSPRITEHOLDER::vf001 -- 0x005ADEC0 -- append a dword to the chunked list: store it in the tail chunk (adding a chunk through vf26 when the list is empty or the tail is full).
//
//   void* __thiscall ZWINOBJSPRITEHOLDER_vf001(ZWINOBJSPRITEHOLDER* this, uint32_t value);              // RET 4; the address just past the stored element
//
// if (!this->4 || this->8->8 == this->0x10) {                                // list empty, or the tail chunk's fill counter equals the capacity
//     c = this.vf26();  c->4 = 0;
//     if (!this->4) { this->4 = c;  c->0 = 0; } else { this->8->4 = c;  c->0 = this->8; }
//     this->8 = c;  c->8 = 0;
// }
// t = this->8;  slot = t + 0x10 + t->8 * 4;  *slot = value;  t->8 += this->0x18;  this->0x14 += 1;  return slot + 4;
// Verified in the function lab (tests/lab/ZWINOBJSPRITEHOLDER_vf001.cpp). Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZWINOBJSPRITEHOLDER_vf001(void* self, void* /*edx*/, uint32_t value) {
    bool grow = (rd<uint32_t>(self, 0x4) == 0);
    if (!grow) grow = (rd<uint32_t>(rdp(self, 0x8), 0x8) == rd<uint32_t>(self, 0x10));
    if (grow) {
        void* const chunk = h2::vcall<void*>(self, 26);
        wr<uint32_t>(chunk, 0x4, 0);
        const uint32_t c = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(chunk));
        if (rd<uint32_t>(self, 0x4) == 0) {
            wr<uint32_t>(self, 0x4, c);
            wr<uint32_t>(chunk, 0x0, 0);
        } else {
            wr<uint32_t>(rdp(self, 0x8), 0x4, c);
            wr<uint32_t>(chunk, 0x0, rd<uint32_t>(self, 0x8));
        }
        wr<uint32_t>(self, 0x8, c);
        wr<uint32_t>(chunk, 0x8, 0);
    }
    void* const tail = rdp(self, 0x8);
    const uintptr_t slot = reinterpret_cast<uintptr_t>(tail) + rd<uint32_t>(tail, 0x8) * 4u + 0x10u;
    wr<uint32_t>(reinterpret_cast<void*>(slot), 0, value);
    void* const tail2 = rdp(self, 0x8);
    wr<uint32_t>(tail2, 0x8, rd<uint32_t>(tail2, 0x8) + rd<uint32_t>(self, 0x18));
    wr<uint32_t>(self, 0x14, rd<uint32_t>(self, 0x14) + 1u);
    return reinterpret_cast<void*>(slot + 4);
}

} // namespace h2::impl
