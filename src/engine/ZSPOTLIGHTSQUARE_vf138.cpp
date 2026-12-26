// ZSPOTLIGHTSQUARE vtable slot 138 -- 0x00443580 -- like vf137 but patches the dword at frame+0x18 and returns the renderer's last result.
//
//   uint32_t __thiscall ZSPOTLIGHTSQUARE_vf138(ZSPOTLIGHTSQUARE* this, uint32_t arg);        // RET 4; EAX = the result of obj->vf32(v, frame) (or the vtable pointer, see below)
//
// this->vf139();                                                      // vtable +0x22C, __thiscall, no args, result ignored
// char frame[0x44];                                                   // the original's `sub esp,0x44` (R2: the callee may write all of it)
// obj = [[g_pSysInterface+0x18A0]+0x18];  v = [[this+8]+0x68];
// obj->vt[0x60](v, frame);                                            // vf24, __thiscall, callee RET 8 (fills `frame`), result ignored
// *(uint32_t*)(frame+0x18) = arg;
// obj = [[g_pSysInterface+0x18A0]+0x18];  v = [[this+8]+0x68];        // re-read from memory after the call (global included)
// return obj->vt[0x80](v, frame);                                     // vf32, __thiscall, RET 8; its result is returned
// Callee-EAX: the receiver `obj` is read from memory (any class), so the last call goes through a naked thunk (ZSPOTLIGHTSQUARE_vf138_Vt32) that preloads ECX = obj, EAX = obj's vtable
// pointer (`mov eax,[ecx]` is the original's last write to EAX before the call) and EDX = v, so a callee that returns without writing EAX gives back the vtable pointer, as the original.
// Global read: 0x006A8C64 (pointer, twice, unchecked). Verified in the function lab (tests/lab/ZSPOTLIGHTSQUARE_vf138.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// push frame ; push v ; mov ecx,ecxv ; mov eax,eaxIn ; mov edx,edxIn ; call fn   -- __thiscall virtual method with TWO stack arguments (RET 8) that may leave EAX untouched
__declspec(naked) uint32_t __stdcall ZSPOTLIGHTSQUARE_vf138_Vt32(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t edxIn, uint32_t v, uint32_t frame) {
    __asm {
        push dword ptr [esp + 24]       // frame
        push dword ptr [esp + 24]       // v (each push moves ESP by 4)
        mov  ecx, [esp + 16]            // ecxv
        mov  eax, [esp + 20]            // eaxIn
        mov  edx, [esp + 24]            // edxIn
        call dword ptr [esp + 12]       // fn
        ret  24
    }
}
} // namespace

uint32_t __fastcall ZSPOTLIGHTSQUARE_vf138(void* self, void* /*edx*/, uint32_t arg) {
    uint8_t frame[0x44];
    h2::vcall<uint32_t>(self, 0x22C / 4);
    {
        const void* const obj = rdp(rdp(h2::gp(0x006A8C64), 0x18A0), 0x18);
        const uint32_t v = rd<uint32_t>(rdp(self, 0x08), 0x68);
        h2::vcall<uint32_t>(obj, 0x60 / 4, v, static_cast<void*>(frame));
    }
    wr<uint32_t>(frame, 0x18, arg);
    const void* const obj = rdp(rdp(h2::gp(0x006A8C64), 0x18A0), 0x18);
    const uint32_t v = rd<uint32_t>(rdp(self, 0x08), 0x68);
    const uint32_t vt = rd<uint32_t>(obj, 0);
    const uint32_t fn = rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0x80);
    return ZSPOTLIGHTSQUARE_vf138_Vt32(fn, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(obj)), vt, v, v, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(frame)));
}

} // namespace h2::impl
