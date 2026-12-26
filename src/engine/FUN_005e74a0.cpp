// FUN_005e74a0 -- 0x005E74A0 -- thunk: return a.vf10() ; the `this` of the method is ignored.
//
//   uint32_t __thiscall FUN_005e74a0(void* /*this*/, void* a);      // RET 4; vtable-only (data refs 0x0065D6CC, 0x0065D824, 0x006613EC): no direct caller; ECX is overwritten before it is read
//
//   return a.vf10() ;      // `mov ecx,[esp+4] ; mov eax,[ecx] ; call [eax+0x28]`, no stack argument (inferred: no push), EAX at the call = a's vtable pointer; EAX = the result
//
// Callee-EAX (R1): a virtual callee may return without writing EAX, and a's class is not known, so the call goes through a naked thunk that loads ECX / EAX like the original.
// Verified in the function lab (tests/lab/FUN_005e74a0.cpp: naked EAX pass-through mock). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

namespace {
// mov ecx,a ; mov eax,[ecx] ; call [eax+0x28]          (EAX = the vtable pointer at the call; no stack argument)
__declspec(naked) uint32_t __stdcall F74A0_Call10(void* /*a*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        call dword ptr [eax + 28h]
        ret  4
    }
}
} // namespace

uint32_t __fastcall FUN_005e74a0(void* /*ecx*/, void* /*edx*/, void* a) {
    return F74A0_Call10(a);
}

} // namespace h2::impl
