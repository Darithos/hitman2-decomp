// FUN_0059d560 -- 0x0059D560 -- timeslicing.h: query the object at this+0: first fill an 8-byte local (6 words) through 0x0059C890, then ask 0x0059C9C0 twice (strict, then relaxed
// parameters) whether the request is satisfied; the byte at *flag tells which query answered.
//
//   uint32_t __thiscall FUN_0059d560(void* this, uint32_t a0, uint32_t a1, uint8_t* flag);     // RET 0xC; EAX = 0 or 1 in full (`mov eax,1`, or `neg eax; sbb eax,eax; neg eax`)
//
//   *flag = 1;
//   0x0059C890(ECX = [this], buf, a1);            // RET 8; reads no ECX itself but hands it on to 0x0059C8E0 (a receiver): ECX = [this] is logged by the mock; buf = 8-byte local (sub esp,8)
//   if (0x0059C9C0(ECX = [this], a0, buf, 0xA, 3, 1.0f /*0x3F800000*/) != 0) return 1;     // RET 0x14, __thiscall (reads ECX first); [this] is RE-READ before each call
//   *flag = 0;
//   return 0x0059C9C0(ECX = [this], a0, buf, 0xA, 0xF, 0.1f /*0x3DCCCCCD*/) != 0;
//
// Floats are passed as their raw dwords (pushed immediates). R2: the local is exactly the 8 bytes the original reserves (`sub esp,8`); the test's mock writes all of them.
// Verified in the function lab (tests/lab/FUN_0059d560.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0059d560(void* self, void* /*edx*/, uint32_t a0, uint32_t a1, uint8_t* flag) {
    uint8_t buf[8];
    *flag = 1;
    h2::callThis<uint32_t>(0x0059C890, h2::rdp(self, 0), buf, a1);
    if (h2::callThis<uint32_t>(0x0059C9C0, h2::rdp(self, 0), a0, buf, 0xAu, 3u, 0x3F800000u) != 0u) return 1u;
    *flag = 0;
    return h2::callThis<uint32_t>(0x0059C9C0, h2::rdp(self, 0), a0, buf, 0xAu, 0xFu, 0x3DCCCCCDu) != 0u ? 1u : 0u;
}

} // namespace h2::impl
