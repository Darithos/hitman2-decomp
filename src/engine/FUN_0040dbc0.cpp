// FUN_0040dbc0 -- 0x0040DBC0 -- forward to slot 1 (+4) of the object passed as the first argument: obj->vf1(a1, 0, a2, a3). `this` is not used.
//
//   uint32_t __thiscall FUN_0040dbc0(void* this /*ignored*/, void* obj, uint32_t a1, uint32_t a2, uint32_t a3);     // RET 0x10 (data references only: 0x0063B9C8, 0x0063BAE8: vtable entries)
//
//   return obj->vf1(a1, 0, a2, a3);       // push a3; push a2; push 0; push a1; ECX = obj; call [eax+4]; the callee pops 16 (RET 16: pinned, the original ends in RET 0x10 right after)
//
// EAX (callee-EAX rule): the original has EAX = [obj] (the vtable pointer) at the call, so a callee that leaves EAX alone hands that back; the call goes through the naked thunk VCall1.
// Verified in the function lab (tests/lab/FUN_0040dbc0.cpp). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

namespace {
// mov ecx, obj ; mov eax, [ecx] ; push a3 ; push a2 ; push 0 ; push a1 ; call [eax+4]
__declspec(naked) uint32_t __stdcall FUN_0040dbc0_VCall1(void* /*obj*/, uint32_t /*a1*/, uint32_t /*a2*/, uint32_t /*a3*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push dword ptr [esp + 16]      // a3
        push dword ptr [esp + 16]      // a2
        push 0
        push dword ptr [esp + 20]      // a1
        call dword ptr [eax + 4]
        ret  16
    }
}
} // namespace

uint32_t __fastcall FUN_0040dbc0(void* /*self*/, void* /*edx*/, void* obj, uint32_t a1, uint32_t a2, uint32_t a3) {
    return FUN_0040dbc0_VCall1(obj, a1, a2, a3);
}

} // namespace h2::impl
