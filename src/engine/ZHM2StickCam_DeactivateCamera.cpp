// ZHM2StickCam_DeactivateCamera -- 0x004F4850 -- ZHM2StickCam method (hm2stickcam.cpp; no direct caller, vtable slot): run 0x004EA0B0 on this, then call virtual slot 27 of the object at
// g_pSysInterface+0x1704 with the address 0x0068C0DC (a .data string/record) as its one argument.
//
//   uint32_t __thiscall ZHM2StickCam_DeactivateCamera(void* this);      // plain RET, no stack argument; EAX = the result of the slot-27 call (see below)
//
//   0x004EA0B0(this);                                  // __thiscall, RET 0 (reads ECX first); its result is dead (EAX is reloaded below)
//   sys = [0x006A8C64];                                // g_pSysInterface (pointer global, never tested for null by the original)
//   obj = [sys + 0x1704];
//   return obj.vf27(0x0068C0DC);                       // `mov edx,[ecx] ; push 0x68C0DC ; call [edx+0x6C]` : slot 0x6C/4 = 27 of whatever vtable obj holds, ONE stack argument popped by the callee
//
// Callee-EAX (R1): as FUN_004f46f0: EAX at the call is `sys`; the call goes through a naked thunk (ECX / EAX / EDX like the original), the lab mock sometimes returns its entry EAX unchanged.
// Verified in the function lab (tests/lab/ZHM2StickCam_DeactivateCamera.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,eaxIn ; mov edx,[ecx] ; push 0x68C0DC ; call [edx+0x6C] ; ret   (the callee pops the argument)
__declspec(naked) uint32_t __stdcall F4850_Call27(void* /*obj*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        push 0x0068C0DC
        call dword ptr [edx + 0x6C]
        ret  8
    }
}
} // namespace

uint32_t __fastcall ZHM2StickCam_DeactivateCamera(void* self, void* /*edx*/) {
    h2::callThis<uint32_t>(0x004EA0B0, self);
    void* const sys = h2::gp(0x006A8C64);
    void* const obj = h2::rdp(sys, 0x1704);
    return F4850_Call27(obj, (uint32_t)(uintptr_t)sys);
}

} // namespace h2::impl
