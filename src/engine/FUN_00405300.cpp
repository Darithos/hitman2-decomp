// FUN_00405300 -- 0x00405300 -- configreader.cpp: setter of a config value at this+f0; on change, store it, tell 0x00405780 about it and forward it to the system interface's slot-58 object.
//
//   uint32_t __thiscall FUN_00405300(void* this, uint32_t v);   // RET 4; EAX = v when unchanged; [0x006A8C64] (g_pSysInterface pointer) when the object at sys+0x189C is null; else the vf58 result
//
//   if ([this+f0] == v) return v;
//   [this+f0] = v;  0x00405780(this, 0x680d9c, v);                   // thiscall, 2 stack args (RET 8); result ignored
//   o = [[0x006A8C64] + 0x189C];  if (o == 0) return [0x006A8C64];
//   return o.vf58(idx 2, [this+f0] (re-read), 2);              // call [vt+0xE8], vtable stored by object o: slot = 0xE8/4 = 58 (vtable of o's class, not named here), 3 stack args
//
// Callee-EAX (R1): EAX at the virtual call is the re-read value [this+f0]; the slot may return without writing EAX, so the call goes through a naked preload thunk.
// Global read: 0x006A8C64 (a pointer). Verified in the function lab (tests/lab/FUN_00405300.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// mov edx,[ecx] ; push 2 ; push eax(val) ; push idx ; call [edx+0xE8]   (EAX = val at the call)
__declspec(naked) uint32_t __stdcall C00405300_Call58(void* /*obj*/, uint32_t /*val*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        push 2
        push eax
        push 2
        call dword ptr [edx + 0xE8]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_00405300(void* self, void* /*edx*/, uint32_t v) {
    if (h2::rd<uint32_t>(self, 0xf0) == v) return v;
    h2::wr<uint32_t>(self, 0xf0, v);
    h2::callThis<uint32_t>(0x00405780, self, (uint32_t)0x680d9c, v);
    void* const sys = h2::gp(0x006A8C64);
    void* const o = h2::rdp(sys, 0x189C);
    if (!o) return (uint32_t)sys;
    return C00405300_Call58(o, h2::rd<uint32_t>(self, 0xf0));
}

} // namespace h2::impl
