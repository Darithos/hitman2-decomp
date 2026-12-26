// ZGEOM vtable slot 7 (00561DB0 variant) -- 0x00561DB0 -- a bare `jmp 0x0043BC70`: TAIL CALL with ECX and the stack unchanged (no arguments, callee RET 0).
//
//   uint32_t __thiscall ZGEOM_vf007_00561DB0(ZGEOM* this);          // EAX: see below
//
// EAX AT THE RET: the function never writes EAX and the final callee can return without writing it (FUN_0043bc70 (ZGEOM vf007) loads ECX=[ecx+8] and returns at `jz 0x0043bc8f` (flag test 0x40040000 or [ecx+0x6c]==0) without writing EAX), so the function hands back the
// CALLER's EAX on that path. The second parameter is therefore `uint32_t entryEax` (the hook stub copies the caller's EAX into EDX for exactly such functions) and the next
// function of the chain is entered through a small naked thunk that loads ECX and EAX. Verified in the function lab (tests/lab/ZGEOM_vf007_00561DB0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- an original __thiscall callee without stack arguments (RET 0) that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZGEOM_vf007_00561DB0_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZGEOM_vf007_00561DB0(void* self, uint32_t entryEax) {
    return ZGEOM_vf007_00561DB0_CallEax0(h2::resolveCall(0x0043BC70), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)), entryEax);
}

} // namespace h2::impl
