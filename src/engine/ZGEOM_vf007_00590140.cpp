// ZGEOM vtable slot 7 (00590140 variant) -- 0x00590140 -- a bare `jmp 0x005953F0`: TAIL CALL with ECX and the stack unchanged (no arguments, callee RET 0).
//
//   uint32_t __thiscall ZGEOM_vf007_00590140(ZGEOM* this);          // EAX: see below
//
// EAX AT THE RET: the function never writes EAX and the final callee can return without writing it (the chain 0x005953F0 -> 0x00561DB0 -> 0x0043BC70 ends in FUN_0043bc70, which returns at `jz 0x0043bc8f` without writing EAX), so the function hands back the
// CALLER's EAX on that path. The second parameter is therefore `uint32_t entryEax` (the hook stub copies the caller's EAX into EDX for exactly such functions) and the next
// function of the chain is entered through a small naked thunk that loads ECX and EAX. Verified in the function lab (tests/lab/ZGEOM_vf007_00590140.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- an original __thiscall callee without stack arguments (RET 0) that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZGEOM_vf007_00590140_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZGEOM_vf007_00590140(void* self, uint32_t entryEax) {
    return ZGEOM_vf007_00590140_CallEax0(h2::resolveCall(0x005953F0), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)), entryEax);
}

} // namespace h2::impl
