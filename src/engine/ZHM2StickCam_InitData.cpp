// ZHM2StickCam_InitData -- 0x004F52F0 -- ZHM2StickCam method (hm2stickcam.cpp; no direct caller, vtable slot): two virtual calls on the object at g_pSysInterface+0x1704: slot 3 with three
// arguments (0x006AF000, 0x0068C0DC, 0), then slot 27 with 0x0068C0DC. Reads no field of this.
//
//   uint32_t __thiscall ZHM2StickCam_InitData(void* this);      // plain RET, no stack argument (ECX unused); EAX = the result of the slot-27 call
//
//   obj = [[0x006A8C64] + 0x1704];
//   obj.vf3(0x006AF000, 0x0068C0DC, 0);       // `push 0 ; push 0x68C0DC ; push 0x6AF000 ; call [edx+0xC]` : three stack arguments, no `add esp` after it = the callee pops 12; result dead
//   obj = [[0x006A8C64] + 0x1704];            // g_pSysInterface is RE-READ (`mov eax,[0x6A8C64]` again) and so is [sys+0x1704]
//   return obj.vf27(0x0068C0DC);              // `push 0x68C0DC ; call [edx+0x6C]`, one argument popped by the callee
//
// 0x006AF000 and 0x0068C0DC are ADDRESSES of globals passed as immediates. The slot-3 arity (3 x 4 bytes) is read from the call site (nothing is pushed before it, the caller does no
// `add esp`), not from a slot target: the object's class is unknown (loaded from a global).
// Callee-EAX (R1): EAX at the slot-27 call is the second read of g_pSysInterface; naked thunk, mock sometimes returns its entry EAX unchanged.
// Verified in the function lab (tests/lab/ZHM2StickCam_InitData.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,eaxIn ; mov edx,[ecx] ; push 0 ; push 0x68C0DC ; push 0x6AF000 ; call [edx+0xC] ; ret   (the callee pops 12; result dead in InitData)
__declspec(naked) uint32_t __stdcall F52F0_Call3(void* /*obj*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        push 0
        push 0x0068C0DC
        push 0x006AF000
        call dword ptr [edx + 0xC]
        ret  8
    }
}
// mov ecx,obj ; mov eax,eaxIn ; mov edx,[ecx] ; push 0x68C0DC ; call [edx+0x6C] ; ret   (the callee pops the argument)
__declspec(naked) uint32_t __stdcall F52F0_Call27(void* /*obj*/, uint32_t /*eaxIn*/) {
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

uint32_t __fastcall ZHM2StickCam_InitData(void* /*self*/, void* /*edx*/) {
    void* const sys1 = h2::gp(0x006A8C64);
    F52F0_Call3(h2::rdp(sys1, 0x1704), (uint32_t)(uintptr_t)sys1);
    void* const sys2 = h2::gp(0x006A8C64);
    return F52F0_Call27(h2::rdp(sys2, 0x1704), (uint32_t)(uintptr_t)sys2);
}

} // namespace h2::impl
