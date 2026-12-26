// STRREFTAB::Clear -- 0x005AFCF0 -- (data ref 0x0065F1CC: slot 3 of the vtable at 0x0065F1C0) empty the table: run the class's own clear method, then release every node of the list, then reset
// the list head and the count.
//
//   uint32_t __thiscall STRREFTAB_Clear(void* this);       // plain RET, no stack argument; EAX = the result of the LAST virtual call made (see below)
//
//   r = this->vf4();                                   // call [vt+0x10], no stack argument (target 0x005AFD20: plain RET); the vtable pointer is read first (`mov eax,[edi]`)
//   node = [this+4];                                   // read AFTER the call
//   while (node != 0) {                                // `cmp esi,ebx(0) ; jz` at the top, `jnz` loop at the bottom
//       next = [node+4];                               // read BEFORE the release call (`mov esi,[esi+4]` precedes `push eax ; call`)
//       r = this->vf25(node);                          // call [vt+0x64], one stack argument (target 0x005ADFA0: RET 4); the vtable pointer is RE-READ every iteration (`mov edx,[edi]`)
//       node = next;
//   }
//   [this+0x14] = 0;  [this+4] = 0;
//   return r;
//
// EAX at the RET is whatever the last call left: the result of vf25 for the last node, or vf4's result when the list was empty (EBX/ESI/EDI are restored, nothing else writes EAX).
// Callee-EAX rule (central audit 2026-11-23): the real slot targets (0x005AFD20, 0x005ADFA0) write EAX, but a subclass may override slot 4 / slot 25 with a function that returns without
// writing EAX (e.g. 0x0047E340 / 0x005ADF70 for slot 4, 0x00442D20 / 0x005EB180 for slot 25), and then the original returns the EAX it had AT THE CALL:
//   vf4 call  (0x005AFCF7): EAX = the vtable pointer (`mov eax,[edi]` ; `call [eax+0x10]`), ECX = this;
//   vf25 call (0x005AFD0D): EAX = the node (`mov eax,esi` before `mov esi,[esi+4]` ; `push eax`), EDX = the vtable, ECX = this.
// Both calls go through naked preload thunks (CallVf4Eax / CallVf25Eax) and the lab mocks are naked EAX pass-throughs.
// Verified in the function lab (tests/lab/STRREFTAB_Clear.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// __stdcall(self): EAX = [self] (the vtable pointer), ECX = self; calls vtable slot 4 (0x10), no argument; returns the callee's EAX untouched.
__declspec(naked) uint32_t __stdcall STRREFTAB_Clear_CallVf4Eax(void* /*self*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [ecx]
        call dword ptr [eax + 0x10]
        ret  4
    }
}
// __stdcall(self, node): EAX = node, ECX = self, EDX = [self]; pushes node and calls vtable slot 25 (0x64); returns the callee's EAX untouched.
__declspec(naked) uint32_t __stdcall STRREFTAB_Clear_CallVf25Eax(void* /*self*/, void* /*node*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [esp + 8]
        mov  edx, dword ptr [ecx]
        push eax
        call dword ptr [edx + 0x64]
        ret  8
    }
}
} // namespace

uint32_t __fastcall STRREFTAB_Clear(void* self, void* /*edx*/) {
    uint32_t r = STRREFTAB_Clear_CallVf4Eax(self);
    void* node = h2::rdp(self, 4);
    while (node != nullptr) {
        void* const next = h2::rdp(node, 4);
        r = STRREFTAB_Clear_CallVf25Eax(self, node);
        node = next;
    }
    h2::wr<uint32_t>(self, 0x14, 0u);
    h2::wr<uint32_t>(self, 0x04, 0u);
    return r;
}

} // namespace h2::impl
