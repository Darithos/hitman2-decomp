// ZBloodSplatters vtable slot 85 -- 0x0044DB70 -- (x87) compute a per-object decay factor from the system time step, store it, then tail-jump to 0x0044D130.
// (ZBloodStains_vf085 is the same code with another constant and field offset.)
//
//   uint32_t __thiscall ZBloodSplatters_vf085(ZBloodSplatters* this);        // RET 0; EAX = what 0x0044D130 leaves in EAX
//
//   sys   = [0x006A8C64];                                          // g_pSysInterface (POINTER global), used unchecked
//   t     = (float)( (float)sys->0x40 * (float)[0x00644528] );     // FLD m32 ; FMUL m32 ; FSTP m32 into the callee's stack argument (x87 rounding, PC-dependent)
//   this->0x6388 = 0x004475A0(0.99f /*0x3F7D70A4*/, t);       // __stdcall(float, float) RET 8, result in ST0 (a pow(base, exp) built on FYL2X/F2XM1), `FSTP m32`
//   return 0x0044D130(this);                                       // tail jump (`jmp 0x0044D130` = `jmp 0x0044D140`), ECX = this, RET 0
//
// EAX AT THE TAIL JUMP: NOT the pointer loaded at the start: the callee 0x004475A0 ends with `mov eax,[esp+4]; and eax,0x80000000; sar eax,31; or eax,1` (its first stack
// argument is the positive constant), so EAX = 1 when the jump is taken; the original simply lets that value flow into the tail target (which gets it as its entry EAX and may
// return it). The whole sequence is therefore kept in ONE `__asm` block (same instructions as the original, the two direct calls through resolved addresses), so that EAX, the
// x87 stack and the precision-control dependent rounding are the original's by construction. `sub esp,4` stands in for the original's `push ecx` (the callee's second
// argument slot, written by the FSTP).
// Callee-EAX: 0x0044D130 is `jmp 0x0044D140`, a plain `ret` function (RET 0) that writes EAX on its own paths (audit_callee_eax: not leaky).
// Global read: 0x006A8C64 (pointer) once at entry; 0x00644528 is a .rdata float constant (read with h2::g, bit-exact copy). Registers: ESI/EDI/EBX are used in the asm block
// (the compiler saves them).
// Verified in the function lab (tests/lab/ZBloodSplatters_vf085.cpp; at FNLAB_PC=24, 53 and 64, with the callee mocked and with the real 0x004475A0). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZBloodSplatters_vf085(void* self, void* /*edx*/) {
    void* const sys = h2::gp(0x006A8C64);
    const uint32_t kBits = h2::g<uint32_t>(0x00644528);
    const uintptr_t fnPow = h2::resolveCall(0x004475A0);
    const uintptr_t fnTail = h2::resolveCall(0x0044D130);
    uint32_t result;
    __asm {
        mov   esi, self
        mov   edi, fnPow
        mov   ebx, fnTail
        mov   eax, sys
        fld   dword ptr [eax + 0x40]
        fmul  dword ptr [kBits]
        sub   esp, 4
        fstp  dword ptr [esp]
        push  0x3F7D70A4
        call  edi
        fstp  dword ptr [esi + 0x6388]
        mov   ecx, esi
        call  ebx
        mov   result, eax
    }
    return result;
}

} // namespace h2::impl
