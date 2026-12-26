// FUN_00428bc0 -- 0x00428BC0 -- reset a buffer/stream holder: tell the system heap, free the raw buffer at this+0x30, destroy the object at this+0x2c, clear the size fields.
// Callers: FUN_00428AF0 0x00428B2B (`mov ecx,esi ; call`), FUN_00425C00 0x00425D2F (tail `jmp`).
//
//   uint32_t __thiscall FUN_00428bc0(void* this);            // plain RET, no stack argument; EAX: see below
//
//   sys = [0x006A8C58];                                      // g_pSysMem (global POINTER, read once, used unchecked): vf53 (`call [eax+0xD4]`), plain RET, no stack argument
//   sys->vf53();
//   eax = [this+0x30];
//   if (eax) { eax = operator_delete(eax);  [this+0x30] = 0; }              // 0x004029D0: __cdecl, one argument, caller pops (`add esp,4`)
//   obj = [this+0x2c];
//   if (obj) { eax = obj->vf0(1);  [this+0x2c] = 0; }                       // `mov edx,[ecx] ; push 1 ; call [edx]`: scalar deleting destructor, __thiscall, RET 4
//   [this+0x34] = 0;  [this+0x38] = 0;
//   return eax;
//
// EAX AT THE RET (callee-EAX rule): `mov eax,[esi+0x30]` is the first write after the vf53 call; nothing writes EAX after the last call except that call, so EAX is
//   * 0 when both fields are 0 (the `cmp eax,edi ; jz` leaves the 0 it loaded),
//   * the result of operator_delete when only +0x30 is set (0x004029D0 returns the EAX of the system heap's slot 3, which writes only AL: its upper bits are whatever were in EAX at the call = the pointer),
//   * the result of the destructor call otherwise (a virtual method of an unknown class: it may return without writing EAX, then the EAX it was entered with = 0 or the delete result).
// Both calls therefore go through naked thunks that preload EAX like the original (EAX = the pointer for delete; EAX = 0 / the delete result for the destructor); the lab mocks sometimes
// return their entry EAX unchanged to prove it. The vf53 result is dead (overwritten by `mov eax,[esi+0x30]`).
// Global read: 0x006A8C58 (pointer). Verified in the function lab (tests/lab/FUN_00428bc0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push arg ; mov eax, eaxIn ; call fn ; add esp,4      -- a __cdecl function with ONE stack argument that may return without writing EAX
__declspec(naked) uint32_t __stdcall FUN_00428bc0_CallCdeclEax1(uintptr_t /*fn*/, uint32_t /*eaxIn*/, uint32_t /*arg*/) {
    __asm {
        mov  edx, dword ptr [esp + 4]
        mov  eax, dword ptr [esp + 8]
        push dword ptr [esp + 12]
        call edx
        add  esp, 4
        ret  12
    }
}
// push arg ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- a __thiscall virtual method with ONE stack argument that may return without writing EAX
__declspec(naked) uint32_t __stdcall FUN_00428bc0_CallThisEax1(uintptr_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*eaxIn*/, uint32_t /*arg*/) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, dword ptr [esp + 8]
        mov  ecx, dword ptr [esp + 12]
        mov  eax, dword ptr [esp + 16]
        call edx
        ret  16
    }
}
uintptr_t FUN_00428bc0_Slot(const void* obj, unsigned slot) {
    return static_cast<uintptr_t>(h2::rd<uint32_t>(h2::rdp(obj, 0), slot * 4));
}
} // namespace

uint32_t __fastcall FUN_00428bc0(void* self, void* /*edx*/) {
    void* const sys = h2::gp(0x006A8C58);
    h2::vcall<uint32_t>(sys, 53);
    uint32_t eax = h2::rd<uint32_t>(self, 0x30);
    if (eax != 0) {
        eax = FUN_00428bc0_CallCdeclEax1(h2::resolveCall(0x004029D0), eax, eax);   // EAX = the pointer at the call (it was just loaded and pushed)
        h2::wr<uint32_t>(self, 0x30, 0u);
    }
    void* const obj = h2::rdp(self, 0x2c);
    if (obj) {
        eax = FUN_00428bc0_CallThisEax1(FUN_00428bc0_Slot(obj, 0), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(obj)), eax, 1u);
        h2::wr<uint32_t>(self, 0x2c, 0u);
    }
    h2::wr<uint32_t>(self, 0x34, 0u);
    h2::wr<uint32_t>(self, 0x38, 0u);
    return eax;
}

} // namespace h2::impl
