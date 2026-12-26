// ZGEOM vtable slot 38 -- 0x0043D110 -- tail-call thunk: ECX = this->0x8 (the object at +8), then `jmp 0x005BCCD0`.
//
//   uint32_t __thiscall ZGEOM_vf038(ZGEOM* this, void* a1, void* a2);        // the jump target's RET 8; EAX = the callee's EAX
//
//   mov ecx,[ecx+8] ; jmp 0x005BCCD0            (a TAIL CALL: the callee's RET 8 is this function's RET, its EAX is ours)
//   return callThis(0x005BCCD0, this->0x8, a1, a2);
//
// EAX AT THE RET: 0x005BCCD0 can return without ever writing EAX (a path with no `mov eax` / `lea eax` before its ret), and then hands back the EAX it was entered with, which in
// the original is the CALLER's EAX (`mov ecx,[ecx+8]; jmp` leaves EAX alone). A C++ call cannot choose EAX, so this takes `uint32_t entryEax` as its second parameter (the hook stub copies the
// caller's EAX into EDX for it) and calls the callee through a small naked thunk that loads ECX, EAX and the stack arguments.
// Verified in the function lab (tests/lab/ZGEOM_vf038.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov eax, eaxIn ; mov ecx, ecxv ; push a2 ; push a1 ; call fn   -- an original __thiscall callee (RET 8) that may return without writing EAX.
__declspec(naked) uint32_t __stdcall CallThisEax2(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
    __asm {
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        mov  edx, [esp + 12]
        mov  ecx, [esp + 16]
        mov  eax, [esp + 20]
        call edx
        ret  20
    }
}
} // namespace

uint32_t __fastcall ZGEOM_vf038(void* self, uint32_t entryEax, void* a1, void* a2) {
    return CallThisEax2(h2::resolveCall(0x005BCCD0), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(rdp(self, 0x8))), entryEax, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(a1)), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(a2)));
}

} // namespace h2::impl
