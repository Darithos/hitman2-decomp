// FUN_00424860 -- 0x00424860 -- accumulate an elapsed-time sample: [this+8..0xB] (64 bit) = now - [this+8..0xB]; [this+4] += 1. (Called by FUN_00424B40 / 004248A0 / 004248F0 / 00424B90.)
//
//   uint32_t __thiscall FUN_00424860(void* this, uint32_t unused);   // RET 4: the stack argument is pushed by the callers (`mov ecx,[esi+4] ; push ecx`) and never read
//
//   sys = [0x006A8C64];                                    // g_pSysInterface (pointer, used unchecked)
//   t = sys.vf75(0x006844F0, 0x127C);                      // call [vt+0x12C], two stack arguments (0x00419A30: rdtsc-based timestamp, RET 8) returning a 64-bit value in EDX:EAX; the pointer is
//                                                          //   the ADDRESS of the global string at 0x006844F0 (a file name), 0x127C a line number
//   lo = (uint32_t)t - this->8 ;  borrow = (uint32_t)t < this->8
//   hi = (uint32_t)(t >> 32) - this->0xC - borrow          // `sub eax,[esi+8] ... sbb edx,ecx`: EDX is the callee's high dword
//   this->8 = lo ; this->0xC = hi ; this->4 += 1 ; return this->4 (the incremented value: `inc eax`, all of EAX)
//
// The slot call goes through a naked thunk (ECX = sys, EAX = the vtable pointer at the call) returning the full EDX:EAX pair as uint64_t.
// Global read: 0x006A8C64 (pointer). Address-of: 0x006844F0 passed as an argument (not accessed here).
// Verified in the function lab (tests/lab/FUN_00424860.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov ecx,sys ; mov eax,[ecx] ; push 0x127C ; push 0x6844F0 ; call [eax+0x12C]      (result in EDX:EAX)
__declspec(naked) uint64_t __stdcall F4860_Call75(void* /*sys*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push 127Ch
        push 6844F0h
        call dword ptr [eax + 12Ch]
        ret  4
    }
}
} // namespace

uint32_t __fastcall FUN_00424860(void* self, void* /*edx*/, uint32_t /*unused*/) {
    const uint64_t t = F4860_Call75(h2::gp(0x006A8C64));
    const uint32_t tlo = static_cast<uint32_t>(t), thi = static_cast<uint32_t>(t >> 32);
    const uint32_t oldLo = h2::rd<uint32_t>(self, 8);
    const uint32_t lo = tlo - oldLo;
    const uint32_t borrow = tlo < oldLo ? 1u : 0u;
    const uint32_t oldHi = h2::rd<uint32_t>(self, 0xC);
    h2::wr<uint32_t>(self, 8, lo);
    const uint32_t n = h2::rd<uint32_t>(self, 4) + 1u;
    h2::wr<uint32_t>(self, 0xC, thi - oldHi - borrow);
    h2::wr<uint32_t>(self, 4, n);
    return n;
}

} // namespace h2::impl
