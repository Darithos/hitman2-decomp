// ZBUTTON vtable slot 194 -- 0x004BEC80 -- when the argument is 1 and this->0x70 == 2: call vf180(1) and return TRUE (AL = 1); otherwise TAIL-JUMP to 0x00486160.
//
//   uint32_t __thiscall ZBUTTON_vf194(ZBUTTON* this, uint32_t arg);             // RET 4; callers read EAX: see below
//
// if (arg == 1 && this->0x70 == 2) { this.vf180(1); return (EAX_after_vf180 & 0xFFFFFF00) | 1; }
// return 0x00486160(this, arg);           // `mov [esp+4],eax(same value) ; jmp 0x00486160`: TAIL CALL, ECX = this, 1 stack argument; the callee is `xor al,al ; ret 4`
//
// EAX AT THE RET (PARTIAL WRITES, both paths):
//   vf180 path : `mov al,1` after the call: only AL is written, so bits 8..31 are what the vf180 call left in EAX (its result; a slot target that returns
//                without writing EAX leaves the VTABLE POINTER, which the original loaded with `mov eax,[ecx]` just before the call). Reproduced as
//                (result & 0xFFFFFF00) | 1, with the vtable pointer preloaded into EAX for the call by a naked thunk (ZBUTTON_vf194_CallEax1).
//   tail path  : EAX at the jump = the ARGUMENT (`mov eax,[esp+4]`); 0x00486160 writes only AL (`xor al,al`) -> EAX = arg & 0xFFFFFF00. The thunk preloads EAX = arg.
// Verified in the function lab (tests/lab/ZBUTTON_vf194.cpp): mocks of slot 180 and of 0x00486160 are naked pass-throughs that log their entry EAX. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; push a0 ; call fn   -- an original __thiscall callee with ONE stack argument (it pops it) whose EAX at entry matters.
__declspec(naked) uint32_t __stdcall ZBUTTON_vf194_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a0) {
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

uint32_t __fastcall ZBUTTON_vf194(void* self, void* /*edx*/, uint32_t arg) {
    const uint32_t me = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    if (arg == 1u && rd<uint32_t>(self, 0x70) == 2u) {
        const uint32_t vt = rd<uint32_t>(self, 0);                                   // mov eax,[ecx]
        const uint32_t fn = rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(vt)), 0x2D0);   // call [eax+0x2d0] = slot 180
        const uint32_t r = ZBUTTON_vf194_CallEax1(fn, me, vt, 1u);
        return (r & 0xFFFFFF00u) | 1u;                                               // mov al,1
    }
    return ZBUTTON_vf194_CallEax1(h2::resolveCall(0x00486160), me, arg, arg);
}

} // namespace h2::impl
