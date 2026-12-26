// ZSoundObject_AddNotifyTarget -- 0x004543F0 -- add a notify target through the sound manager and store the manager's answer at +0x34.
//
//   uint32_t __thiscall ZSoundObject_AddNotifyTarget(void* this, uint32_t target);     // RET 4; EAX = the manager's result (also stored)
//
//   mgr = [ [0x006A8C64] + 0x189C ];                            // g_pSysInterface (global POINTER) -> sound manager, used unchecked
//   r = mgr.vf66([this+0x34], target);                           // call [vtable+0x108]; stack arguments pushed as (target, [this+0x34]), the callee pops both
//   [this+0x34] = r;  return r;
//
// EAX AT THE RET (callee-EAX): the virtual call's result; the receiver is a loaded pointer (any class), so the call goes through a naked thunk that loads ECX, EDX (= the vtable) and EAX
// (= [this+0x34], the value the original has in EAX at the call); the lab mock sometimes returns its entry EAX unchanged. The result is also stored to +0x34, so a wrong EAX would corrupt the
// object. Slot arity (2 stack arguments, RET 8) is inferred from the two pushes and the missing `add esp`.
// Callers: 0x004CF830, 0x00592AD0 (PlaySound), 0x005848F1, 0x0058490F: `mov ecx,..; push target ; call`.
// Verified in the function lab (tests/lab/ZSoundObject_AddNotifyTarget.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov edx,[ecx] ; mov eax,cur ; push a ; push eax ; call [edx+0x108]
__declspec(naked) uint32_t __stdcall ZSoundObject_AddNotifyTarget_CallVf66(void* /*obj*/, uint32_t /*cur*/, uint32_t /*a*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [ecx]
        mov  eax, [esp + 8]
        push dword ptr [esp + 12]
        push eax
        call dword ptr [edx + 0x108]
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZSoundObject_AddNotifyTarget(void* self, void* /*edx*/, uint32_t target) {
    void* const mgr = h2::rdp(h2::gp(0x006A8C64), 0x189C);
    const uint32_t cur = h2::rd<uint32_t>(self, 0x34);
    const uint32_t r = ZSoundObject_AddNotifyTarget_CallVf66(mgr, cur, target);
    h2::wr<uint32_t>(self, 0x34, r);
    return r;
}

} // namespace h2::impl
