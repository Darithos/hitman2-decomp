// FUN_00593ec0 -- 0x00593EC0 -- undercarriagecar.cpp: transforms every wheel / contact record of a vehicle through the vehicle's transform object and hands the results to the per-record update.
//
//   uint32_t __thiscall FUN_00593ec0(void* this);          // plain RET, no stack argument; ECX = this (`mov esi,ecx`); EAX = [this+0x8C] (the last count loaded)
//
//   for (i = 0, e = this+0xA68, s = this+0xAC; i < (int)[this+0x88]; ++i, e += 0x5D, s += 0x133) {
//       v = { [e-8], [e-4], [e] };                          // a 12-byte stack vector (frame `sub esp,0xC`)
//       [this+0x84]->slot34(&v);                            // 0x88 / 4, one stack argument = &v (the callee transforms v in place); receiver unknown
//       0x00597F90(ecx = s, &v);                            // __thiscall RET 4
//   }
//   for (i = 0, e = this+0xBDC, s = this+0x578; i < (int)[this+0x8C]; ++i, e += 0x35, s += 0x133) { same body }
//   return the last [this+0x8C] load (`mov eax,[esi+0x8c]` at 0x00593F28, and after each pass of the second loop).
//
// Written as C++ (two counted loops; the count is re-read after every body like the original). No EAX subtlety: the virtual call's result is unused and EAX is overwritten by the count load. EDX is not read
// after any call without a reload. R2: the 12-byte local vector has the whole `sub esp,0xC` room. receiver unknown slot 34 (1 pop assumed). Direct callee 0x00597F90 (thiscall RET 4).
// Verified in the function lab (tests/lab/FUN_00593ec0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00593ec0(void* self, void* /*edx*/) {
    uint32_t v[3];
    int32_t n = h2::rd<int32_t>(self, 0x88);
    if (n > 0) {
        uint8_t* s = static_cast<uint8_t*>(self) + 0xAC;
        uint8_t* e = static_cast<uint8_t*>(self) + 0xA68;
        int32_t i = 0;
        do {
            v[1] = h2::rd<uint32_t>(e, static_cast<uintptr_t>(-4));
            v[2] = h2::rd<uint32_t>(e, 0);
            v[0] = h2::rd<uint32_t>(e, static_cast<uintptr_t>(-8));
            h2::vcall<uint32_t>(h2::rdp(self, 0x84), 34, v);
            h2::callThis<uint32_t>(0x00597F90, s, v);
            n = h2::rd<int32_t>(self, 0x88);
            ++i;
            e += 0x5D;
            s += 0x133;
        } while (i < n);
    }
    n = h2::rd<int32_t>(self, 0x8C);
    if (n > 0) {
        uint8_t* s = static_cast<uint8_t*>(self) + 0x578;
        uint8_t* e = static_cast<uint8_t*>(self) + 0xBDC;
        int32_t i = 0;
        do {
            v[0] = h2::rd<uint32_t>(e, static_cast<uintptr_t>(-8));
            v[2] = h2::rd<uint32_t>(e, 0);
            v[1] = h2::rd<uint32_t>(e, static_cast<uintptr_t>(-4));
            h2::vcall<uint32_t>(h2::rdp(self, 0x84), 34, v);
            h2::callThis<uint32_t>(0x00597F90, s, v);
            n = h2::rd<int32_t>(self, 0x8C);
            ++i;
            e += 0x35;
            s += 0x133;
        } while (i < n);
    }
    return static_cast<uint32_t>(n);
}

} // namespace h2::impl
