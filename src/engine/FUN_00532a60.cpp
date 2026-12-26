// FUN_00532a60 -- 0x00532A60 -- inline from sysmemnew.h (unnamed; a method of the Hitman 2 GUI gfx-handler family, called from 0x00532BF0 with 0 and from 0x00532D60 with 1):
// shows (flag != 0) or hides (flag == 0) every geom of the embedded reference list at this+0x180 and the three geoms whose refs sit at this+0x254 / +0x258 / +0x25C.
//
//   uint32_t __thiscall FUN_00532a60(void* this, uint8_t show);   // RET 4 (the byte argument is read as a byte)
//
//   S = g_pSysInterface (0x006A8C64), DB = [S+0x98], GeomRefToPtr = 0x00424330 / GeomPtrToRef = 0x00424310 (both thiscall RET 4 on DB, through a `mov ecx,[ecx+4]` tail jump)
//   if (!show) this[+0x264] = GeomPtrToRef(DB, this->vf33()->vf181());                (vf33 = +0x84, vf181 = +0x2D4, no arguments)
//   L = this+0x180 (an embedded list with its own vtable);  L->vf18(cur);  r = L->vf20(cur);   (+0x48 / +0x50, 1 argument: a 12-byte cursor in the 0xC-byte frame)
//   while (cur[0]) { G = GeomRefToPtr(DB, r);  show ? G->vf175() : G->vf176();  r = L->vf20(cur); }   (+0x2BC / +0x2C0, no arguments; G is not null-checked)
//   A = GeomRefToPtr(DB, this[+0x254]);  B = ... this[+0x258];  C = ... this[+0x25C];
//   show:  A/B/C (if not null) ->vf175();  return this->vf33()->vf180(GeomRefToPtr(DB, this[+0x264]))   (+0x2D0, 1 argument; the vtable of vf33's result is read BEFORE the lookup)
//   hide:  A/B/C (if not null) ->vf176();  return the last EAX
// EAX AT THE RET: show: the result of vf180, entered with EAX = the GeomRefToPtr result (callee-EAX rule: preload thunk Call180).
//   hide: the original leaves the EAX of the last vf176 call: C->vf176() entered with EAX = [C] (its vtable); if C is null B->vf176() entered with the EAX left by A's call (or, when A is null,
//   by `mov al,[esp+0x20]`: C's lookup result with AL = the flag byte = 0); if B is null too A->vf176() entered with EAX = [A]; all three null: (C & ~0xFF) | flag = 0. Every vf176 call that can
//   reach EAX goes through the naked preload thunk Call176 with that entry EAX.
// Receivers: G / A / B / C come from geom refs (any geom); the original pushes no argument before vf175 / vf176 (a receiver whose slot popped stack words would unbalance the original
// itself), so the 0-argument reading is the original's own; the audit's ZWINDOWS / ZWinGfxHandler / ZBUTTON disagreement is noted as `receiver unknown` in the report.
// Verified in tests/lab/FUN_00532a60.cpp. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// obj->vf176() (+0x2C0, no arguments) entered with EAX = eaxIn; returns the callee's EAX.
__declspec(naked) uint32_t __fastcall FUN_00532a60_Call176(void* /*obj*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  eax, edx
        mov  edx, dword ptr [ecx]
        call dword ptr [edx + 0x2c0]
        ret
    }
}
// obj->vf180(arg) (+0x2D0, 1 argument) through the vtable `vt` read earlier, entered with EAX = arg (the original pushes EAX); returns the callee's EAX.
__declspec(naked) uint32_t __fastcall FUN_00532a60_Call180(void* /*obj*/, void* /*vt*/, uint32_t /*arg*/) {
    __asm {
        mov  eax, dword ptr [esp + 4]
        push eax
        call dword ptr [edx + 0x2d0]
        ret  4
    }
}
} // namespace

uint32_t __fastcall FUN_00532a60(void* self, void* /*edx*/, uint32_t show32) {
    const uint8_t show = static_cast<uint8_t>(show32);
    if (show == 0) {
        void* o = h2::vcall<void*>(self, 33);
        const uint32_t p = h2::vcall<uint32_t>(o, 181);
        h2::wr<uint32_t>(self, 0x264, h2::callThis<uint32_t>(0x00424310, h2::rdp(h2::gp(0x006A8C64), 0x98), p));
    }
    void* list = static_cast<uint8_t*>(self) + 0x180;
    uint32_t cur[3];                                    // the original's 0xC-byte frame
    h2::vcall<uint32_t>(list, 18, cur);
    uint32_t r = h2::vcall<uint32_t>(list, 20, cur);
    while (cur[0] != 0) {
        void* g = h2::callThis<void*>(0x00424330, h2::rdp(h2::gp(0x006A8C64), 0x98), r);
        if (show != 0) h2::vcall<uint32_t>(g, 175);
        else FUN_00532a60_Call176(g, h2::rd<uint32_t>(g, 0));     // as the original: `mov eax,[ecx] ; call [eax+0x2C0]` (result unused)
        r = h2::vcall<uint32_t>(list, 20, cur);
    }
    void* a = h2::callThis<void*>(0x00424330, h2::rdp(h2::gp(0x006A8C64), 0x98), h2::rd<uint32_t>(self, 0x254));
    void* b = h2::callThis<void*>(0x00424330, h2::rdp(h2::gp(0x006A8C64), 0x98), h2::rd<uint32_t>(self, 0x258));
    void* cc = h2::callThis<void*>(0x00424330, h2::rdp(h2::gp(0x006A8C64), 0x98), h2::rd<uint32_t>(self, 0x25C));
    if (show != 0) {
        if (a) h2::vcall<uint32_t>(a, 175);
        if (b) h2::vcall<uint32_t>(b, 175);
        if (cc) h2::vcall<uint32_t>(cc, 175);
        void* o = h2::vcall<void*>(self, 33);
        void* vt = h2::rdp(o, 0);
        const uint32_t g = h2::callThis<uint32_t>(0x00424330, h2::rdp(h2::gp(0x006A8C64), 0x98), h2::rd<uint32_t>(self, 0x264));
        return FUN_00532a60_Call180(o, vt, g);
    }
    uint32_t eax = (static_cast<uint32_t>(reinterpret_cast<uintptr_t>(cc)) & 0xFFFFFF00u) | show;
    if (a) eax = FUN_00532a60_Call176(a, h2::rd<uint32_t>(a, 0));
    if (b) eax = FUN_00532a60_Call176(b, eax);
    if (cc) eax = FUN_00532a60_Call176(cc, h2::rd<uint32_t>(cc, 0));
    return eax;
}

} // namespace h2::impl
