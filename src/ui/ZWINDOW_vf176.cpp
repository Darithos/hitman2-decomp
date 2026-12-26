// ZWINDOW::vf176 -- 0x004C41B0 -- if `this` is on the parent chain that vf181 of the object vf170 returns starts from, tell that object (vf182); then vf48(1).
//
//   uint32_t __thiscall ZWINDOW_vf176(ZWINDOW* this, uint32_t, uint32_t);                              // RET 8 (both arguments unused); vf48's EAX with the low byte cleared
//
// r = this.vf170().vf181();
// if (r) { p = r;  while (p != this) { p = p.vf9();  if (!p) goto done; }  this.vf170().vf182(r, 0); }
// done: return this.vf48(1) & 0xFFFFFF00;
// Verified in the function lab (tests/lab/ZWINDOW_vf176.cpp). Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZWINDOW_vf176(void* self, void* /*edx*/, uint32_t, uint32_t) {
    void* const a = h2::vcall<void*>(self, 170);
    void* const r = h2::vcall<void*>(a, 181);
    if (r != nullptr) {
        void* p = r;
        bool found = true;
        while (p != self) {
            p = h2::vcall<void*>(p, 9);
            if (p == nullptr) { found = false; break; }
        }
        if (found) {
            void* const b = h2::vcall<void*>(self, 170);
            h2::vcall<void>(b, 182, r, 0u);
        }
    }
    return h2::vcall<uint32_t>(self, 48, 1u) & 0xFFFFFF00u;
}

} // namespace h2::impl
