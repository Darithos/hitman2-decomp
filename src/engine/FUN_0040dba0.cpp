// FUN_0040dba0 -- 0x0040DBA0 -- two virtual calls on the object passed as the argument: slot 14 (+0x38) with no arguments, then slot 12 (+0x30) with argument 1 (a "release/delete" pair).
//
//   uint32_t __thiscall FUN_0040dba0(void* this /*ignored*/, void* obj);           // RET 4 (data references only: 0x0063B9C4, 0x0063BAE4: vtable entries); EAX = the slot-12 callee's EAX
//
//   obj->vf14();                                            // `mov eax,[esi]; mov ecx,esi; call [eax+0x38]`: no stack argument (the callee's RET 0)
//   return obj->vf12(1);                                    // `mov edx,[esi]` (vtable RE-READ after the first call); `push 1; mov ecx,esi; call [edx+0x30]` (the callee pops 4)
//
// EAX (callee-EAX rule): both calls are on an arbitrary class (obj is an argument). The first call has EAX = the vtable pointer; the second has EAX = the FIRST call's EAX (nothing touches EAX in
// between: `mov edx,[esi]` and the push do not). A callee that leaves EAX alone therefore hands back those values; both calls go through naked thunks that load EAX like the original (VCall14, VCall12).
// Arities (RET 0 for slot 14, RET 4 for slot 12) are pinned by the original itself: after the calls it only does `pop esi; ret 4`.
// Verified in the function lab (tests/lab/FUN_0040dba0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov ecx, obj ; mov eax, [ecx] ; call [eax+0x38]
__declspec(naked) uint32_t __stdcall FUN_0040dba0_VCall14(void* /*obj*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        call dword ptr [eax + 38h]
        ret  4
    }
}
// mov ecx, obj ; mov edx, [ecx] ; mov eax, eaxIn ; push 1 ; call [edx+0x30]
__declspec(naked) uint32_t __stdcall FUN_0040dba0_VCall12(void* /*obj*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [ecx]
        mov  eax, [esp + 8]
        push 1
        call dword ptr [edx + 30h]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_0040dba0(void* /*self*/, void* /*edx*/, void* obj) {
    const uint32_t r1 = FUN_0040dba0_VCall14(obj);
    return FUN_0040dba0_VCall12(obj, r1);
}

} // namespace h2::impl
