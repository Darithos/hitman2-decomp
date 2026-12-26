// CLevelControl02_Command -- 0x004FA020 -- c0_2.cpp: level-control command hook of mission 0_2. When the command id a1 equals the id stored at [this+0x261] it reacts to the pending speech flags:
// flag [this+0x268] -> play "Play22Speech", flag [this+0x269] -> play "Play61Speech" (both clear the flag and, if the speech object [this+0x26A] exists, ask the interface object for the string
// "Continue" of "AllLevels_Interface" and hand it to the speech object); neither flag -> set [this+0x267] = 1. Then the base class command 0x005063E0 runs.
//
//   uint32_t __thiscall CLevelControl02_Command(void* this, uint32_t a1, uint32_t a2);       // RET 8; EAX = the result of 0x005063E0 (its EAX preloaded with a2, see below)
//
//   if ((uint16_t)a1 == w[this+0x261]) {
//       if (b[this+0x268])      { this->vf58("Play22Speech"); o = [this+0x26A]; b[this+0x268] = 0; if (o) Continue(this); }          // [[this]+0xE8], one argument (the string's address 0x0068C9D8)
//       else if (b[this+0x269]) { this->vf58("Play61Speech"); o = [this+0x26A]; b[this+0x269] = 0; if (o) Continue(this); }          // 0x0068C9A4
//       else b[this+0x267] = 1;
//   }
//   return 0x005063E0(this, a1, a2);                                                           // __thiscall, RET 8 (CLevelControl::Command)
//   Continue: s = [[g_pSysInterface + 0x98] + 0xAE0]->vf0(0x0068C9B4 "AllLevels_Interface", 0x0068C9CC "Continue");   // [[s]], two arguments
//             [this+0x26A] (re-read after the call)->vf38(s);                                  // [[o]+0x98], one argument
//
// Callee-EAX: EAX at the final call is a2 (`mov eax,[esp+0x10]; push eax`) and 0x005063E0 starts with `mov ax,[esp+4]` (it writes AX only on some paths and may return with a 16-bit result), so the final call
// goes through a naked thunk that loads ECX / EAX like the original; the lab mock of 0x005063E0 is a naked pass-through that sometimes returns its entry EAX.
// Receivers: slot 58 is the own vtable (pops 4, one push); slot 0 of the interface object and slot 38 of the speech object are plain pops of their pushes (2 / 1). Global read: 0x006A8C64 (pointer).
// Verified in the function lab (tests/lab/CLevelControl02_Command.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,this ; mov eax,a2 ; push a2 ; push a1 ; call fn   (an original __thiscall callee with two stack arguments whose result EAX may be the entry EAX)
__declspec(naked) uint32_t __stdcall CLC02_CallBase(uintptr_t /*fn*/, void* /*ecx*/, uint32_t /*a1*/, uint32_t /*a2*/) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 16]
        push eax
        push dword ptr [esp + 16]
        call edx
        ret  16
    }
}

void CLC02_Continue(void* self) {
    void* const sys = h2::gp(0x006A8C64);
    void* const iface = h2::rdp(h2::rdp(sys, 0x98), 0xAE0);
    const uint32_t s = h2::vcall<uint32_t>(iface, 0, h2::gaddr(0x0068C9B4), h2::gaddr(0x0068C9CC));
    h2::vcall<uint32_t>(h2::rdp(self, 0x26A), 38, s);
}
} // namespace

uint32_t __fastcall CLevelControl02_Command(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    if (static_cast<uint16_t>(a1) == h2::rd<uint16_t>(self, 0x261)) {
        if (h2::rd<uint8_t>(self, 0x268) != 0) {
            h2::vcall<uint32_t>(self, 58, h2::gaddr(0x0068C9D8));
            const uint32_t o = h2::rd<uint32_t>(self, 0x26A);
            h2::wr<uint8_t>(self, 0x268, 0);
            if (o != 0) CLC02_Continue(self);
        } else if (h2::rd<uint8_t>(self, 0x269) != 0) {
            h2::vcall<uint32_t>(self, 58, h2::gaddr(0x0068C9A4));
            const uint32_t o = h2::rd<uint32_t>(self, 0x26A);
            h2::wr<uint8_t>(self, 0x269, 0);
            if (o != 0) CLC02_Continue(self);
        } else {
            h2::wr<uint8_t>(self, 0x267, 1);
        }
    }
    return CLC02_CallBase(h2::resolveCall(0x005063E0), self, a1, a2);
}

} // namespace h2::impl
