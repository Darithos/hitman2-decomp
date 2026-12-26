// ZGEOM vtable slot 36 -- 0x0043D0D0 -- tail-call thunk: ECX = this->0x8 (the object at +8), then `jmp 0x005BD5D0`.
//
//   uint32_t __thiscall ZGEOM_vf036(ZGEOM* this, void* a1);        // the jump target's RET 4; EAX = the callee's EAX
//
//   mov ecx,[ecx+8] ; jmp 0x005BD5D0            (a TAIL CALL: the callee's RET 4 is this function's RET, its EAX is ours)
//   return callThis(0x005BD5D0, this->0x8, a1);
//
// EAX AT THE RET: 0x005BD5D0 can return without ever writing EAX (a path with no `mov eax` / `lea eax` before its ret), and then hands back the EAX it was entered with, which in
// the original is the CALLER's EAX (`mov ecx,[ecx+8]; jmp` leaves EAX alone). A C++ call cannot choose EAX, so this takes `uint32_t entryEax` as its second parameter (the hook stub copies the
// caller's EAX into EDX for it) and calls the callee through a small naked thunk that loads ECX, EAX and the stack arguments.
// Verified in the function lab (tests/lab/ZGEOM_vf036.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov eax, eaxIn ; mov ecx, ecxv ; push a1 ; call fn   -- an original __thiscall callee (RET 4) that may return without writing EAX.
__declspec(naked) uint32_t __stdcall CallThisEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
} // namespace

uint32_t __fastcall ZGEOM_vf036(void* self, uint32_t entryEax, void* a1) {
    return CallThisEax1(h2::resolveCall(0x005BD5D0), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(rdp(self, 0x8))), entryEax, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(a1)));
}

} // namespace h2::impl
