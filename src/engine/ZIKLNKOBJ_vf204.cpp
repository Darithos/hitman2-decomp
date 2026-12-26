// ZIKLNKOBJ vtable slot 204 -- 0x00470780 -- forward the three stack arguments to 0x00613860 on the object stored at this+0x6C.
//
//   uint32_t __thiscall ZIKLNKOBJ_vf204(ZIKLNKOBJ* this, uint32_t a1, uint32_t a2, uint32_t a3);   // RET 12 (the callee's); EAX = the callee's result, see below
//
// return callThis(0x00613860, this->0x6C, a1, a2, a3);     // `mov eax,[esp+0xc]; mov ecx,[ecx+0x6c]; mov [esp+0xc],eax; jmp 0x00613860` (the store re-writes a3 with itself)
//
// EAX AT THE JUMP IS a3 (the original loads it from [esp+0xc]) and 0x00613860 can return WITHOUT writing EAX: when [ecx+0x264] is 0 it does `ret 0xc` straight away.
// Then the original returns a3. A C++ call cannot choose EAX, so the call goes through a small naked thunk that loads ECX and EAX first (CallThisEax3).
// (EDX at the jump is not an input of the callee.)
// Verified in the function lab (tests/lab/ZIKLNKOBJ_vf204.cpp): the lab mock of 0x00613860 sometimes returns its entry EAX unchanged. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; push a3, a2, a1 ; call fn   -- an original __thiscall callee with three stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall CallThisEax3(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2, uint32_t a3) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        call edx
        ret  24
    }
}
} // namespace

uint32_t __fastcall ZIKLNKOBJ_vf204(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    return CallThisEax3(h2::resolveCall(0x00613860), rd<uint32_t>(self, 0x6C), a3, a1, a2, a3);
}

} // namespace h2::impl
