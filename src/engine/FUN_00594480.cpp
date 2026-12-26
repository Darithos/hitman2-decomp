// FUN_00594480 -- 0x00594480 -- undercarriagecar.cpp: for every wheel record copy its position vector, bring it into the car frame and hand the second component to the wheel's
// suspension object.
//
//   uint32_t __thiscall FUN_00594480(void* this);     // plain RET, no stack argument; EAX = the last value read from [this+0x8C]
//
//   float v[3];                                                                 // sub esp,0xc: the 12-byte local at [esp+0x10]
//   n1 = [this+0x88];
//   if (n1 > 0) { i = 0; do { 0x00598240(this+0xAC+i*0x133, v); 0x005941D0(this, v); 0x00596D60(this+0xA44+i*0x5D, v[1]); ++i; } while (i < [this+0x88]); }
//   n2 = [this+0x8C];
//   if (n2 > 0) { i = 0; do { 0x00598240(this+0x578+i*0x133, v); 0x005941D0(this, v); 0x00596BC0(this+0xBB8+i*0x35, v[1]); ++i; } while (i < [this+0x8C]); }
//
// Callees (all __thiscall, ECX first): 0x00598240 (out pointer, RET 4: copies three dwords of the record into v), 0x005941D0 (v pointer, RET 4: FUN_005941d0 of this file family, rewrites v
// in place), 0x00596D60 / 0x00596BC0 (ONE stack argument = the raw dword v[1] read back from the stack AFTER 0x005941D0, RET 4 through a tail jump to 0x005BA990). The local v is 12 bytes as in
// the original frame (R2). Results of the calls are ignored; EAX is the last read of [this+0x8C]. Convention from the asm: `mov esi,ecx` (ECX = this), no stack argument, plain RET.
// Verified in the function lab (tests/lab/FUN_00594480.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00594480(void* self, void* /*edx*/) {
    uint8_t* const p = static_cast<uint8_t*>(self);
    uint32_t v[3];                                          // the original's 12-byte local at [esp+0x10]
    const int32_t n1 = h2::rd<int32_t>(self, 0x88);
    if (n1 > 0) {
        int32_t i = 0;
        do {
            h2::callThis<uint32_t>(0x00598240, p + 0xAC + i * 0x133, v);
            h2::callThis<uint32_t>(0x005941D0, self, v);
            h2::callThis<uint32_t>(0x00596D60, p + 0xA44 + i * 0x5D, v[1]);
            ++i;
        } while (i < h2::rd<int32_t>(self, 0x88));
    }
    int32_t n2 = h2::rd<int32_t>(self, 0x8C);
    if (n2 > 0) {
        int32_t i = 0;
        do {
            h2::callThis<uint32_t>(0x00598240, p + 0x578 + i * 0x133, v);
            h2::callThis<uint32_t>(0x005941D0, self, v);
            h2::callThis<uint32_t>(0x00596BC0, p + 0xBB8 + i * 0x35, v[1]);
            ++i;
            n2 = h2::rd<int32_t>(self, 0x8C);
        } while (i < n2);
    }
    return static_cast<uint32_t>(n2);
}

} // namespace h2::impl
