// ZWindControl_Init -- 0x004B1840 -- vtable method (data ref 0x0064E858): forward the second stack argument to the real init body 0x004B1780.
//
//   uint32_t __thiscall ZWindControl_Init(void* this, uint32_t a, uint32_t b);   // RET 8 (a is never read); EAX = whatever 0x004B1780 leaves in EAX
//
//   mov eax,[esp+8] ; push eax ; call 0x004B1780 (ECX = this untouched) ; ret 8      ->      return 0x004B1780(this, b);
//
// Callee-EAX (R1): the callee 0x004B1780 (__thiscall, one stack argument, RET 4) ends in `pop edi ; pop esi ; pop ebx ; add esp,0xC ; ret 4` after a loop and never writes EAX on that exit,
// so its result is the EAX it held when it was entered (or the leftovers of the loop): `b` (the `mov eax,[esp+8]` result stays in EAX across the `push eax`). The call therefore goes through
// the naked thunk below that enters it with EAX = b, ECX = this, one stack argument. No caller xref (the function is reached only through the vtable), the convention is read from the asm:
// ECX is passed on unchanged, RET 8.
// Verified in the function lab (tests/lab/ZWindControl_Init.cpp; the callee is a naked EAX pass-through mock). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov edx,fn ; mov ecx,ecxv ; mov eax,eaxIn ; push a1 ; call edx   -- an original __thiscall callee with one stack argument whose EAX at entry matters.
__declspec(naked) uint32_t __stdcall ZWindControl_Init_CallEax1(uintptr_t /*fn*/, void* /*ecxv*/, uint32_t /*eaxIn*/, uint32_t /*a1*/) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        push dword ptr [esp + 16]
        call edx
        ret  16
    }
}
} // namespace

uint32_t __fastcall ZWindControl_Init(void* self, void* /*edx*/, uint32_t /*a*/, uint32_t b) {
    return ZWindControl_Init_CallEax1(h2::resolveCall(0x004B1780), self, b, b);
}

} // namespace h2::impl
