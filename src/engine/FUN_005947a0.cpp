// FUN_005947a0 -- 0x005947A0 -- undercarriagecar.cpp: update every wheel record with the time step [this+0x98] and raise [this+0x80] to 1.0f when any wheel reports its flag.
//
//   uint32_t __thiscall FUN_005947a0(void* this);     // plain RET, no stack argument; EAX = the last value read from [this+0x8C]
//
//   n1 = [this+0x88];  [this+0x80] = 0;
//   if (n1 > 0) { i = 0; do { 0x005980C0(this+0xAC+i*0x133, [this+0x98]); if (byte [this+0xBC+i*0x133] != 0) [this+0x80] = 0x3F800000; ++i; } while (i < [this+0x88]); }
//   n2 = [this+0x8C];
//   if (n2 > 0) { i = 0; do { 0x005980C0(this+0x578+i*0x133, [this+0x98]); if (byte [this+0x588+i*0x133] != 0) [this+0x80] = 0x3F800000; ++i; } while (i < [this+0x8C]); }
//
// 0x005980C0 is __thiscall with one stack argument (RET 4); the flag byte is read AFTER the call (the callee updates the record; element + 0x10). The argument [this+0x98] is read before
// every call. Results of the call are ignored. Convention from the asm: `mov esi,ecx` (ECX = this), no stack argument, plain RET. Verified in the function lab
// (tests/lab/FUN_005947a0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005947a0(void* self, void* /*edx*/) {
    uint8_t* const p = static_cast<uint8_t*>(self);
    const int32_t n1 = h2::rd<int32_t>(self, 0x88);
    h2::wr<uint32_t>(self, 0x80, 0u);
    if (n1 > 0) {
        int32_t i = 0;
        do {
            h2::callThis<uint32_t>(0x005980C0, p + 0xAC + i * 0x133, h2::rd<uint32_t>(self, 0x98));
            if (p[0xBC + i * 0x133] != 0) h2::wr<uint32_t>(self, 0x80, 0x3F800000u);
            ++i;
        } while (i < h2::rd<int32_t>(self, 0x88));
    }
    int32_t n2 = h2::rd<int32_t>(self, 0x8C);
    if (n2 > 0) {
        int32_t i = 0;
        do {
            h2::callThis<uint32_t>(0x005980C0, p + 0x578 + i * 0x133, h2::rd<uint32_t>(self, 0x98));
            if (p[0x588 + i * 0x133] != 0) h2::wr<uint32_t>(self, 0x80, 0x3F800000u);
            ++i;
            n2 = h2::rd<int32_t>(self, 0x8C);
        } while (i < n2);
    }
    return static_cast<uint32_t>(n2);
}

} // namespace h2::impl
