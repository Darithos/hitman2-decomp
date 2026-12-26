// FUN_0053a0a0 -- 0x0053A0A0 (guimain.cpp; direct callers FUN_00539EE0 at 0x00539FD1, FrameUpdate at 0x005376A8) -- look the object at this+0x72 up in the engine database (g_pSysInterface->0x98) and, when it is derived from class id
// 0x002003E8, run ToggleNightvisionGoggles (0x0051D500) on it.
//
//   uint32_t __thiscall FUN_0053a0a0(void* this);              // plain RET, no stack argument
//
//   ref = dword[this + 0x72];                                    // `mov eax,[ecx+0x72]` (an unaligned dword)
//   obj = 0x00424330([0x006A8C64]->0x98 /*ECX*/, ref);           // GeomRefToPtr: __thiscall, 1 stack argument (RET 4); the result is dereferenced (`mov edx,[esi]`)
//   r = obj->vf115(0x002003E8);                                  // vtable +0x1CC, __thiscall, 1 stack argument (RET 4); EAX at the call = obj; only AL is tested
//   if (!(r & 0xFF)) return r;                                   // `jz` -> `pop esi ; ret` : EAX = the VIRTUAL CALL'S EAX in full (junk above AL)
//   return 0x0051D500(obj /*ECX*/);                                 // __thiscall, no stack argument, plain RET; `mov ecx,esi ; pop esi ; jmp 0x0051D500` is a tail jump to a callee with no stack argument and a plain RET: a call + return is equivalent (ESI is a callee-saved register of ours)
//
// Globals: 0x006A8C64 (g_pSysInterface, pointer, read unchecked once). Callee-EAX (the rule bites twice here): (1) the virtual call's EAX reaches this function's EAX, and its target may
// return without writing EAX, so it goes through a naked preload thunk with EAX = obj (`mov esi,eax` leaves it there); (2) 0x0051D500 (ToggleNightvisionGoggles) returns with only AL written on some paths
// (its early exit `mov al,[esi+0x1165]` ... `ret` keeps the entry EAX in bits 8..31) and its entry EAX is the virtual call's result: a second naked preload thunk with EAX = r.
// 0x00424330 is `mov ecx,[ecx+4] ; jmp 0x00428470`, which writes the full EAX on both paths (no thunk).
// Verified in the function lab (tests/lab/FUN_0053a0a0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- a __thiscall method with NO stack argument (plain RET) that may return without writing EAX
__declspec(naked) uint32_t __stdcall FUN_0053a0a0_Call0(uintptr_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
// push a1 ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- a __thiscall virtual method with ONE stack argument (RET 4) that may return without writing EAX
__declspec(naked) uint32_t __stdcall FUN_0053a0a0_Call1(uintptr_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*eaxIn*/, uint32_t /*a1*/) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
uintptr_t slotFn(const void* obj, unsigned slot) {
    return static_cast<uintptr_t>(h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(h2::rd<uint32_t>(obj, 0))), slot * 4));
}
uint32_t ptrBits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall FUN_0053a0a0(void* self, void* /*edx*/) {
    const uint32_t ref = h2::rd<uint32_t>(self, 0x72);
    const void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const void* const obj = h2::callThis<const void*>(0x00424330, engine, ref);
    const uint32_t r = FUN_0053a0a0_Call1(slotFn(obj, 115), ptrBits(obj), ptrBits(obj), 0x002003E8u);
    if ((r & 0xFFu) == 0u) return r;
    return FUN_0053a0a0_Call0(h2::resolveCall(0x0051D500), ptrBits(obj), r);
}

} // namespace h2::impl
