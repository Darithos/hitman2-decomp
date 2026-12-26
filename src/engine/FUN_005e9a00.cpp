// FUN_005e9a00 -- 0x005E9A00 -- vm_image_info.cpp: finish a running 128-bit hash (MD5 style): append the bit count, the padding block and the length, then copy the 16 state bytes out.
//
//   uint32_t __thiscall FUN_005e9a00(void* this, uint32_t out);      // RET 4; ECX = this; EAX = the result of the last call 0x005EA380
//
//   buf[8] (local, the frame the original reserves with `sub esp,8`);
//   0x005EA380(buf, this+0x10, 8);                         // encode the 64-bit count: __stdcall, 3 arguments (RET 0xC), copies n bytes
//   idx = ([this+0x10] >> 3) & 0x3F;  n = ((idx < 0x38) ? 0x38 : 0x78) - idx;
//   0x005E9940(this, 0x0069CC28, n);                       // update: __thiscall, 2 arguments (RET 8): the padding table in .data (address-of a global)
//   0x005E9940(this, buf, 8);                              // update with the encoded count
//   return 0x005EA380(out, this, 0x10);                    // encode the 16 state bytes into `out`
//
// Callee-EAX: the last call 0x005EA380 returns early without writing EAX only when its third argument is 0; here it is the constant 0x10, so EAX is always written by its copy loop (no preload
// thunk needed; the mock in the test writes all of EAX). Verified in the function lab (tests/lab/FUN_005e9a00.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_005e9a00(void* self, void* /*edx*/, uint32_t out) {
    uint8_t buf[8];
    h2::callStd<uint32_t>(0x005EA380, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(buf)), reinterpret_cast<uint32_t>(static_cast<uint8_t*>(self) + 0x10), 8u);
    const uint32_t idx = (h2::rd<uint32_t>(self, 0x10) >> 3) & 0x3Fu;
    const uint32_t n = ((idx < 0x38u) ? 0x38u : 0x78u) - idx;
    h2::callThis<uint32_t>(0x005E9940, self, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::gaddr(0x0069CC28))), n);
    h2::callThis<uint32_t>(0x005E9940, self, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(buf)), 8u);
    return h2::callStd<uint32_t>(0x005EA380, out, reinterpret_cast<uint32_t>(self), 0x10u);
}

} // namespace h2::impl
