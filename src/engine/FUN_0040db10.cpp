// FUN_0040db10 -- 0x0040DB10 -- call slot 34 (+0x88) of the object held in the global 0x006A8C60 with (value, 1). `this` is not used.
//
//   uint32_t __thiscall FUN_0040db10(void* this /*ignored*/, uint32_t value);     // RET 4 (data references only: 0x0063B9A0, 0x0063BAC0: vtable entries); EAX = the callee's EAX
//
//   obj = [0x006A8C60];                                    // a global POINTER, used unchecked
//   return obj->vf34(value, 1);                            // `mov eax,[obj]; push 1; push value; call [eax+0x88]`, ECX = obj; the callee pops 8 (RET 8: pinned, the original ends in RET 4 right after)
//
// EAX (callee-EAX rule): the original has EAX = the vtable pointer at the call, so a callee that leaves EAX alone hands that back; the call goes through the naked thunk VCall34 (loads ECX = obj,
// EAX = [obj], pushes 1 and the value). The global is read ONCE, before the argument is loaded (`mov ecx,[0x6A8C60]; mov edx,[esp+4]`).
// Global read: 0x006A8C60 (pointer; the test gives it a mock object with a vtable). Verified in the function lab (tests/lab/FUN_0040db10.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov ecx, obj ; mov eax, [ecx] ; push 1 ; push value ; call [eax+0x88]
__declspec(naked) uint32_t __stdcall FUN_0040db10_VCall34(void* /*obj*/, uint32_t /*value*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push 1
        push dword ptr [esp + 12]
        call dword ptr [eax + 88h]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_0040db10(void* /*self*/, void* /*edx*/, uint32_t value) {
    void* const obj = h2::gp(0x006A8C60);
    return FUN_0040db10_VCall34(obj, value);
}

} // namespace h2::impl
