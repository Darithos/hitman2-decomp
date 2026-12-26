// ZAllocMany vtable slot 10 -- 0x0045FE70 -- forwards its one argument unchanged to ZGEOM_vf010 (0x0043B930).
//
//   uint32_t __thiscall ZAllocMany_vf010(ZAllocMany* this, uint32_t arg);       // callee RET 4: 1 stack argument; callers read EAX: see below
//
// return 0x0043B930(this, arg);           // `mov eax,[esp+4] ; mov [esp+4],eax ; jmp 0x0043B930`: TAIL CALL, ECX = this, EAX = arg at the jump
//
// EAX AT THE RET (CALLEE-EAX): the original's EAX at the jump is the ARGUMENT (`mov eax,[esp+4]`). 0x0043B930 begins `mov al,[esp+4]` (only AL, the same byte of the
// argument that is already there), so EAX = arg at its entry; its arg-is-zero path ends in `jmp [edx+0x34]` (slot 13 of the receiver) and its other path in
// `call [eax+0x38]` after `mov eax,[ecx]`; a slot target that returns without writing EAX hands the argument back in EAX. A plain callThis would return whatever the
// compiler had in EAX, so a naked thunk loads ECX and EAX = arg before the call (ZAllocMany_vf010_CallEax1).
// Verified in the function lab (tests/lab/ZAllocMany_vf010.cpp): the mock of 0x0043B930 returns its entry EAX unchanged half of the time and logs it. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; push a0 ; call fn   -- an original __thiscall callee with ONE stack argument (it pops it).
__declspec(naked) uint32_t __stdcall ZAllocMany_vf010_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a0) {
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

uint32_t __fastcall ZAllocMany_vf010(void* self, void* /*edx*/, uint32_t arg) {
    return ZAllocMany_vf010_CallEax1(h2::resolveCall(0x0043B930), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)), arg, arg);
}

} // namespace h2::impl
