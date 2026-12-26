// ZSPOTLIGHTSQUARE vtable slot 137 -- 0x00443510 -- refresh the light's shape through the renderer object (g_pSysInterface+0x18A0 -> +0x18): query it into a frame buffer,
// patch one dword of the buffer with the argument, send the buffer back, then call this->vf131(1).
//
//   uint32_t __thiscall ZSPOTLIGHTSQUARE_vf137(ZSPOTLIGHTSQUARE* this, uint32_t arg);        // RET 4; EAX = the result of this->vf131(1)
//
// this->vf139();                                                      // vtable +0x22C, __thiscall, no args, result ignored
// char frame[0x44];                                                   // the original's `sub esp,0x44` (R2: the callee may write all of it)
// obj = [[g_pSysInterface+0x18A0]+0x18];  v = [[this+8]+0x68];
// obj->vt[0x60](v, frame);                                            // vf24, __thiscall, callee RET 8 (the callee fills `frame`)
// *(uint32_t*)(frame+0x1C) = arg;
// obj = [[g_pSysInterface+0x18A0]+0x18];  v = [[this+8]+0x68];        // everything is re-read from memory after the call (global included)
// obj->vt[0x80](v, frame);                                            // vf32, RET 8, result ignored
// return this->vf131(1);                                              // vtable +0x20C = ZLIGHT_vf131 (0x0043A4E0) in ZSPOTLIGHTSQUARE and both subclasses: it writes ALL of EAX on
//                                                                     // every path (mov eax,[ecx+0x18]; or/and eax; ret 4), so a plain virtual call returns the right EAX
// Global read: 0x006A8C64 (pointer, twice, unchecked). Verified in the function lab (tests/lab/ZSPOTLIGHTSQUARE_vf137.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZSPOTLIGHTSQUARE_vf137(void* self, void* /*edx*/, uint32_t arg) {
    uint8_t frame[0x44];
    h2::vcall<uint32_t>(self, 0x22C / 4);
    {
        const void* const obj = rdp(rdp(h2::gp(0x006A8C64), 0x18A0), 0x18);
        const uint32_t v = rd<uint32_t>(rdp(self, 0x08), 0x68);
        h2::vcall<uint32_t>(obj, 0x60 / 4, v, static_cast<void*>(frame));
    }
    wr<uint32_t>(frame, 0x1C, arg);
    {
        const void* const obj = rdp(rdp(h2::gp(0x006A8C64), 0x18A0), 0x18);
        const uint32_t v = rd<uint32_t>(rdp(self, 0x08), 0x68);
        h2::vcall<uint32_t>(obj, 0x80 / 4, v, static_cast<void*>(frame));
    }
    return h2::vcall<uint32_t>(self, 0x20C / 4, 1u);
}

} // namespace h2::impl
