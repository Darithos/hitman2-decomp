// FUN_004f46f0 -- 0x004F46F0 -- ZHM2StickCam method (hm2stickcam.cpp; no direct caller, vtable slot): run 0x004E9FF0 on this, then call virtual slot 5 of the object at g_pSysInterface+0x1704
// with the address 0x0068C0DC (a .data string/record) as its one argument.
//
//   uint32_t __thiscall FUN_004f46f0(void* this);      // plain RET, no stack argument; EAX = the result of the slot-5 call (see below)
//
//   0x004E9FF0(this);                                  // __thiscall, RET 0 (reads ECX first); its result is dead (EAX is reloaded below)
//   sys = [0x006A8C64];                                // g_pSysInterface (pointer global, never tested for null by the original)
//   obj = [sys + 0x1704];
//   return obj.vf5(0x0068C0DC);                        // `mov edx,[ecx] ; push 0x68C0DC ; call [edx+0x14]` : slot 0x14/4 = 5 of whatever vtable obj holds, ONE stack argument popped by the callee
//
// Callee-EAX (R1): the slot target is a virtual method of an object loaded from a global (any class) that may return without writing EAX; EAX at the call is `sys` (the global's value, loaded
// into EAX and not overwritten before the call). The call goes through a naked thunk that loads ECX / EAX / EDX like the original, and the lab mock sometimes returns its entry EAX unchanged.
// 0x0068C0DC is the ADDRESS of a global (`push imm`), passed as an immediate.
// Verified in the function lab (tests/lab/FUN_004f46f0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,eaxIn ; mov edx,[ecx] ; push 0x68C0DC ; call [edx+0x14] ; ret   (the callee pops the argument)
__declspec(naked) uint32_t __stdcall F46F0_Call5(void* /*obj*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        push 0x0068C0DC
        call dword ptr [edx + 0x14]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_004f46f0(void* self, void* /*edx*/) {
    h2::callThis<uint32_t>(0x004E9FF0, self);
    void* const sys = h2::gp(0x006A8C64);
    void* const obj = h2::rdp(sys, 0x1704);
    return F46F0_Call5(obj, (uint32_t)(uintptr_t)sys);
}

} // namespace h2::impl
