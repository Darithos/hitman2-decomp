// FUN_00425090 -- 0x00425090 -- thunk: forward three stack arguments to 0x005C1830 in registers (data ref 0x0063F4D0; also called through computed calls in RegisterZMsg).
//
//   uint32_t __stdcall FUN_00425090(void* a1, void* a2, void* a3);      // RET 0xC: three stack arguments, ECX / EDX are NOT read (stdcall shape, kept as the __fastcall(ecx, edx, ...) form)
//
//   return 0x005C1830(ECX = a1, EDX = a2, push a3);                      // ECX = a1 (a pointer to a string pointer), EDX = a2 (a pointer to a dword the callee clears), one stack
//                                                                        //   argument a3 (a pointer to a dword the callee clears), RET 4. It is a string hash: it clears *a2 and *a3 and
//                                                                        //   folds every character of **a1 into them (calls 0x004C3ED0 with EDX = 8 / 9)
//
// 0x005C1830 reads BOTH ECX and EDX (`mov esi,edx`) before writing them, so the call goes through a naked thunk that loads ECX, EDX and EAX like the original (EAX = a3 at the call; the
// callee starts with `xor eax,eax` and writes the full EAX on every path, so the result is the callee's full EAX).
// Verified in the function lab (tests/lab/FUN_00425090.cpp; the callee is mocked). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,a1 ; mov edx,a2 ; mov eax,a3 ; push eax ; call fn      (fn = the lab-resolvable address of 0x005C1830)
__declspec(naked) uint32_t __stdcall F5090_Call(uintptr_t /*fn*/, void* /*ecxv*/, void* /*edxv*/, void* /*a3*/) {
    __asm {
        mov  ecx, [esp + 8]
        mov  edx, [esp + 0Ch]
        mov  eax, [esp + 10h]
        push eax
        call dword ptr [esp + 8]
        ret  10h
    }
}
} // namespace

uint32_t __fastcall FUN_00425090(void* /*ecx*/, void* /*edx*/, void* a1, void* a2, void* a3) {
    return F5090_Call(h2::resolveCall(0x005C1830), a1, a2, a3);
}

} // namespace h2::impl
