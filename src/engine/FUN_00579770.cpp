// FUN_00579770 -- 0x00579770 -- forward a call to slot 6 of the object passed as the FOURTH argument: obj->vf6(a3, a1, a2). Vtable data references only (0x0065D874 and 0x0065D878 = slots
// 15 and 16 of the vtable 0x0065D838 stored by 0x00579430; integration sk: corrected from "29 and 30", the vtable ends at its slot 17 = 0); no direct caller.
//
//   uint32_t __stdcall-shaped FUN_00579770(<ECX never read>, uint32_t a1, uint32_t a2, uint32_t a3, void* obj);     // RET 0x10; EAX = the virtual call's EAX
//
//   ecx = obj;  eax = [obj];                            // `mov ecx,[esp+0x10] ; mov eax,[ecx]`
//   push a2 ; push a1 ; push a3 ;                       // three stack arguments, FIRST C argument = a3
//   return call [eax + 0x18];                           // slot 0x18/4 = 6 of the OBJECT's own vtable; ECX = obj, EAX = the vtable pointer at the call; the slot pops its arguments
//
// Receiver class unknown (a pointer argument): the arity of slot 6 is taken from the three pushes (the receiver is not one of the ZClassInfo classes of data/vtables_raw.json, whose slot 6
// targets pop 0, 4, 8 or 12 bytes depending on the class).
// Callee-EAX rule: the call's EAX is the function's EAX and the slot target may return without writing EAX, so the call goes through a naked preload thunk that enters it with
// ECX = obj, EAX = the vtable pointer and the three arguments (the lab mock is a naked pass-through that returns its entry EAX unchanged for part of the cases).
// Verified in the function lab (tests/lab/FUN_00579770.cpp). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

namespace {
// (EDX = the last pushed value, as in the original) mov ecx, obj ; mov eax, [ecx] ; push f3 ; push f2 ; push f1 ; call [eax+0x18]   -- the callee pops the 12 bytes (RET 12).
__declspec(naked) uint32_t __stdcall FUN_00579770_Vcall6(void* /*obj*/, uint32_t /*f1*/, uint32_t /*f2*/, uint32_t /*f3*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        mov  edx, dword ptr [esp]
        call dword ptr [eax + 18h]
        ret  16
    }
}
} // namespace

uint32_t __fastcall FUN_00579770(void* /*ecx*/, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3, void* obj) {
    return FUN_00579770_Vcall6(obj, a3, a1, a2);
}

} // namespace h2::impl
