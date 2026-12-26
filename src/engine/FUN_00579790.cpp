// FUN_00579790 -- 0x00579790 -- forward a call to slot 6 of the object passed as the FIRST argument: obj->vf6(a2). The third argument is never read. Vtable data references only
// (0x0065D698 and 0x0065D818); no direct caller.
//
//   uint32_t __stdcall-shaped FUN_00579790(<ECX never read>, void* obj, uint32_t a2, uint32_t /*a3 unused*/);     // RET 0xC; EAX = the virtual call's EAX
//
//   ecx = obj;  edx = a2;  eax = [obj];                 // `mov ecx,[esp+4] ; mov edx,[esp+8] ; mov eax,[ecx]`
//   push a2 ;
//   return call [eax + 0x18];                           // slot 0x18/4 = 6 of the OBJECT's own vtable; ECX = obj, EAX = the vtable pointer at the call; the slot pops its argument
//
// Receiver class unknown (a pointer argument): the arity of slot 6 is taken from the one push (see FUN_00579770).
// Callee-EAX rule: the call's EAX is the function's EAX and the slot target may return without writing EAX, so the call goes through a naked preload thunk that enters it with
// ECX = obj, EAX = the vtable pointer and the argument (the lab mock is a naked pass-through that returns its entry EAX unchanged for part of the cases).
// Verified in the function lab (tests/lab/FUN_00579790.cpp). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

namespace {
// (EDX = the last pushed value, as in the original) mov ecx, obj ; mov eax, [ecx] ; push f1 ; call [eax+0x18]   -- the callee pops the 4 bytes (RET 4).
__declspec(naked) uint32_t __stdcall FUN_00579790_Vcall6(void* /*obj*/, uint32_t /*f1*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push dword ptr [esp + 8]
        mov  edx, dword ptr [esp]
        call dword ptr [eax + 18h]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_00579790(void* /*ecx*/, void* /*edx*/, void* obj, uint32_t a2, uint32_t /*a3*/) {
    return FUN_00579790_Vcall6(obj, a2);
}

} // namespace h2::impl
