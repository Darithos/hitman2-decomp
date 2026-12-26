// FUN_00495d30 -- 0x00495D30 -- cut-sequence character-sound event timer check: compare ((sys+0x38) - [this+0x7A]) * 25 (a 64-bit multiply by 0x6400 and arithmetic shift right by 10, low dword)
// scaled by 1/1024 with the integer at this+0x82 and, when the scaled value is below or equal (but not unordered), call slot 51 of the object at g_pSysInterface+0x189C with 0.
//
//   uint32_t __thiscall FUN_00495d30(void* this);      // plain RET, no stack argument; EAX = (r2 & 0xFFFF0000) | x87 status word, or the full result of the slot 51 call
//
//   d = (int32)([sys+0x38] - [this+0x7A]);
//   r2 = low32((int64)d * 0x6400 >> 10);                         // 0x005A2380 (__allmul, stdcall RET 0x10) then 0x005A2350 (__allshr, EDX:EAX, CL=10): compiler runtime helpers, same value
//   ST1 = (float)r2 * [0x0063B854] (= 1/1024);  ST0 = (int32)[this+0x82];  fcompp ; fnstsw ax    // EAX = (r2 & 0xFFFF0000) | status word (the original's AX write)
//   if ((AH & 0x41) is exactly one of C0 (ST0 < ST1) / C3 (equal))                              // `test ah,0x41 ; jp skip`: skipped when the parity of AH&0x41 is even (ST0 > ST1 or unordered)
//       return [[sys+0x189C]].vf51(0);                           // call [eax+0xCC] (0xCC/4 = 51), 1 stack arg; EAX at the call = the vtable pointer ([ecx], `mov eax,[ecx]`)
//   return EAX;
//
// x87: the fild / fmul / fild / fcompp / fnstsw stay real instructions in an __asm block (the status word reaches EAX). The two direct calls are pure runtime helpers (64-bit multiply and
// shift): the C++ computes the same low dword inline. Callee-EAX: the slot 51 call goes through a naked preload thunk (EAX = vtable pointer, as `mov eax,[ecx]`). Global read once (kept in EDI).
// Verified in the function lab (tests/lab/FUN_00495d30.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,[ecx] ; push 0 ; call [eax+0xCC]
__declspec(naked) uint32_t __stdcall F95D30_Call51(void* /*obj*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [ecx]
        push 0
        call dword ptr [eax + 0xCC]
        ret  4
    }
}
} // namespace

uint32_t __fastcall FUN_00495d30(void* self, void* /*edx*/) {
    void* const sys = h2::gp(0x006A8C64);
    const uint32_t a = h2::rd<uint32_t>(sys, 0x38);
    const uint32_t b = h2::rd<uint32_t>(self, 0x7A);
    const int32_t d = static_cast<int32_t>(a - b);
    const uint32_t r2 = static_cast<uint32_t>(static_cast<uint64_t>((static_cast<int64_t>(d) * 0x6400LL) >> 10));
    volatile uint32_t loc = r2;
    uint32_t eaxv;
    uint8_t* const p = static_cast<uint8_t*>(self);
    __asm {
        fild  dword ptr [loc]
        fmul  dword ptr ds:[0x0063B854]
        mov   ecx, p
        fild  dword ptr [ecx + 0x82]
        fcompp
        mov   eax, r2
        fnstsw ax
        mov   eaxv, eax
    }
    const uint32_t t = (eaxv >> 8) & 0x41u;
    if (t == 0u || t == 0x41u) return eaxv;                   // parity even: `jp` taken
    void* const obj = h2::rdp(sys, 0x189C);
    return F95D30_Call51(obj);
}

} // namespace h2::impl
