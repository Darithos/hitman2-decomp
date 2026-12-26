// FUN_005974a0 -- 0x005974A0 -- movealongpath.cpp (CMoveAlongPath): forward to a virtual method of the path object at this+0x4F: `obj.vf129(0, a1, a2)`.
//
//   uint32_t __thiscall FUN_005974a0(void* this, uint32_t a1, uint32_t a2);     // RET 8 (caller 0x00597513, FindSplineVal: `push a2 ; push a1 ; mov ecx,this ; call`); EAX = the virtual call's EAX
//
//   obj = [this+0x4F];                                // odd offset (packed class): unaligned dword read
//   return obj.vf129(0, a1, a2);                      // `call [vt+0x204]`: slot 0x204/4 = 129 of the object's OWN vtable (class unknown: the field holds whichever path object was set);
//                                                     //   three stack arguments pushed in the order a2, a1, 0 (so the callee sees 0, a1, a2) and popped by the callee (RET 12: the
//                                                     //   original has no `add esp` after the call and returns with RET 8 itself)
//
// R1 / callee-EAX: EAX at the call is the object's vtable pointer (`mov eax,[ecx]`), EDX = a1 (the last `mov edx,[esp+8]`); the callee may return without writing EAX, so the virtual call goes
// through a naked thunk that enters it with the original's ECX / EAX / EDX and the callee's EAX is returned as it comes back.
// Verified in the function lab (tests/lab/FUN_005974a0.cpp): the slot is a naked pass-through mock that logs its entry EAX / ECX / its three stack arguments. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,[ecx] ; mov edx,a2 ; push edx ; mov edx,a1 ; push edx ; push 0 ; call [eax+0x204]    (the original's exact register state at the call)
__declspec(naked) uint32_t __stdcall FUN_005974a0_CallV129(void* /*obj*/, uint32_t /*a1*/, uint32_t /*a2*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [ecx]
        mov  edx, dword ptr [esp + 12]
        push edx
        mov  edx, dword ptr [esp + 12]
        push edx
        push 0
        call dword ptr [eax + 0x204]
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_005974a0(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    void* const obj = h2::rdp(self, 0x4F);
    return FUN_005974a0_CallV129(obj, a1, a2);
}

} // namespace h2::impl
