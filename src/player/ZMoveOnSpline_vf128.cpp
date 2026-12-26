// ZMoveOnSpline vtable slot 128 -- 0x005925A0 -- advance the frame stamp at this+0xC0 to the current system frame (g_pSysInterface+0x34) and, if it is a new frame and the spline helper is set, run vf170.
//
//   uint32_t __thiscall ZMoveOnSpline_vf128(ZMoveOnSpline* this);            // plain RET; EAX = see below
//
// if (this->0xC0 + 1 != [0x006A8C64]->0x34) {                    // g_pSysInterface (global POINTER, used unchecked; read at the start, again after the call, and again on the other path)
//     if ((uint8_t)0x005971F0(this->0x5C /*ECX*/) != 0) {        // __thiscall, no stack args: setnz al of ([ecx+0x4F] != 0); only AL is tested
//         this.vf170();                                          // vtable +0x2A8, no stack args, result ignored
//         sys = [0x006A8C64];                                    // RE-READ after the call
//         this->0xC0 = sys->0x34;
//         return (sys & 0xFFFFFF00) | 1;                         // `mov al,1` with EAX = sys (the last `mov eax,[0x6A8C64]`)
//     }
// }
// sys = [0x006A8C64];  v = sys->0x34;  this->0xC0 = v;           // third read of the global (`mov edx,[..]` ; `mov eax,[edx+0x34]`)
// return v & 0xFFFFFF00;                                         // `xor al,al` with EAX = v
// Callee-EAX: no callee result reaches EAX (the AL of 0x005971F0 is only tested, vf170's result is overwritten).
// Verified in the function lab (tests/lab/ZMoveOnSpline_vf128.cpp): the vf170 mock re-points the global at a second system block, so every re-read is checked in position. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZMoveOnSpline_vf128(void* self, void* /*edx*/) {
    const uint32_t stamp = h2::rd<uint32_t>(self, 0xC0);
    const uint32_t frame = h2::rd<uint32_t>(h2::gp(0x006A8C64), 0x34);
    if (stamp + 1u != frame) {
        const uint32_t ok = h2::callThis<uint32_t>(0x005971F0, h2::rdp(self, 0x5C));
        if ((ok & 0xFFu) != 0u) {
            h2::vcall<uint32_t>(self, 170);
            const void* const sys = h2::gp(0x006A8C64);
            h2::wr<uint32_t>(self, 0xC0, h2::rd<uint32_t>(sys, 0x34));
            return (static_cast<uint32_t>(reinterpret_cast<uintptr_t>(sys)) & 0xFFFFFF00u) | 1u;
        }
    }
    const uint32_t v = h2::rd<uint32_t>(h2::gp(0x006A8C64), 0x34);
    h2::wr<uint32_t>(self, 0xC0, v);
    return v & 0xFFFFFF00u;
}

} // namespace h2::impl
