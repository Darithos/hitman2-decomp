// ZActor vtable slot 340 -- 0x004649D0 -- "leave" counter: decrement the nesting counter at this+0x557 and, when it reaches 0, restore the actor's geometry flag handling and tell the
// helper object at g_pSysInterface+0x189C.
//
//   uint32_t __thiscall ZActor_vf340(ZActor* this);                  // plain RET; EAX see below (second parameter = the caller's EAX on entry)
//
// this->0x557 -= 1;   (a read-modify-write `dec dword ptr [esi+0x557]`, unaligned)
// if (this->0x557 != 0) return;                                     // EAX = the CALLER's EAX, untouched: `entryEax`
// flags = [this->0x08 + 0x3C];
// if (!(flags & 0x800)) this.vf48(1);                              // call [vtable+0xC0], 1 stack arg; the result is overwritten by the next load
// sys = [0x006A8C64];                                               // g_pSysInterface (global POINTER, unchecked): EAX = sys from here on
// helper = [sys + 0x189C];                                          // may be null
// if (helper) helper.vf33(this);                                    // call [vtable+0x84], 1 stack arg (RET 4), entered with EAX = sys
// return EAX;                                                       // = sys, or the result of helper.vf33
// EAX AT THE RET / callee-EAX: counter != 0 returns the caller's EAX (entryEax, hook stub copies it to EDX). Otherwise EAX = sys (`mov eax,[0x6A8C64]`) or the result of the helper's vf33
// (unknown class, may return without writing EAX), so that call goes through a naked thunk preloading ECX = helper and EAX = sys like the original.
// Global read: 0x006A8C64 (pointer, used unchecked). Verified in the function lab (tests/lab/ZActor_vf340.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push arg ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- a __thiscall virtual method with ONE stack argument that may return without writing EAX
__declspec(naked) uint32_t __stdcall ZActor_vf340_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t arg) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
uint32_t ptrBits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
uintptr_t slotFn(const void* obj, unsigned slot) {
    return static_cast<uintptr_t>(h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(h2::rd<uint32_t>(obj, 0))), slot * 4));
}
} // namespace

uint32_t __fastcall ZActor_vf340(void* self, uint32_t entryEax) {
    const uint32_t n = h2::rd<uint32_t>(self, 0x557) - 1;
    h2::wr<uint32_t>(self, 0x557, n);
    if (n != 0) return entryEax;
    const uint32_t flags = h2::rd<uint32_t>(h2::rdp(self, 8), 0x3C);
    if ((flags & 0x800u) == 0) h2::vcall<uint32_t>(self, 48, 1u);                     // result overwritten below
    void* const sys = h2::gp(0x006A8C64);
    uint32_t eax = ptrBits(sys);                                                       // mov eax,[0x6A8C64]
    void* const helper = h2::rdp(sys, 0x189C);
    if (helper) eax = ZActor_vf340_CallEax1(slotFn(helper, 33), ptrBits(helper), eax, ptrBits(self));
    return eax;
}

} // namespace h2::impl
