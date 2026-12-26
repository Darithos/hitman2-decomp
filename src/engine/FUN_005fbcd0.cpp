// FUN_005fbcd0 -- 0x005FBCD0 -- ask the COM object `this` (an IKsPropertySet-like interface, slot 5 = QuerySupport) whether property `edx` of the set 0x00661CB8 is supported for
// both Get and Set (support bits 0 and 1 both set).
//
//   uint32_t __fastcall FUN_005fbcd0(void* this /*ECX*/, uint32_t propId /*EDX*/);      // TRUE REGISTER CONVENTION: ECX and EDX are inputs (EDX is pushed), plain RET, no stack argument
//                                                                                     // (callers 0x005FBD7B and 0x005FC055: `mov ecx,[esi+4] ; mov edx,1 ; call`)
//   uint32_t support = 0;                                   // one dword of frame (`push ecx` ... `mov [esp+0x14],0`): the callee writes at most that
//   hr = this->vf5(this, 0x00661CB8, propId, &support);     // call [vt+0x14]: __stdcall COM method, four stack arguments (RET 0x10), ECX = this is left over
//   if (hr < 0) return 0;
//   return ((support & 3) == 3) ? 1 : 0;
// EAX AT THE RET: all of EAX, 0 or 1 (`xor eax,eax` / `sbb eax,eax ; inc eax`). The COM call goes through a naked thunk that loads ECX / EAX like the original (EAX = vtable pointer).
// Verified in the function lab (tests/lab/FUN_005fbcd0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,[ecx] ; push out ; push propId ; push 0x661CB8 ; push ecx ; call [eax+0x14]
__declspec(naked) uint32_t __stdcall F5CD0_Call5(void* /*obj*/, uint32_t /*propId*/, uint32_t* /*out*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [ecx]
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push 0x00661CB8
        push ecx
        call dword ptr [eax + 0x14]
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_005fbcd0(void* self, uint32_t propId) {
    uint32_t support = 0;
    const int32_t hr = static_cast<int32_t>(F5CD0_Call5(self, propId, &support));
    if (hr < 0) return 0u;
    return ((support & 3u) == 3u) ? 1u : 0u;
}

} // namespace h2::impl
