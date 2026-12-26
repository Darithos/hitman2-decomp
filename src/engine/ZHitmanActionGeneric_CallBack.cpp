// ZHitmanActionGeneric_CallBack -- 0x00526AD0 -- ZHitmanActionGeneric::CallBack (virtual, vtable slot at 0x0065941C, no direct caller): when this[+0x14] (a message name pointer) is non-zero, register
// it with the engine (RegisterZMsg 0x004206E0, id 0xDA5 and the source-file string 0x006902F8) and hand the id to the owner object this[+0xC] through its virtual slot 72. Always returns AL = 0.
//
//   uint32_t __thiscall ZHitmanActionGeneric_CallBack(void* this);   // plain RET, no stack argument; EAX = (callee EAX & 0xFFFFFF00) on the call path, 0 otherwise
//
//   n = this[+0x14];  if (n == 0) return 0;                          // `xor al,al` with EAX = 0
//   owner = this[+0xC];  vt = owner[0];  eng = [[g_pSysInterface 0x006A8C64] + 0x98];
//   id = 0x004206E0(eng /*ECX*/, n, 0, 0x006902F8, 0x00000DA5);      // RegisterZMsg, __thiscall, RET 0x10: FOUR arguments (the first `push 0` of the sequence is NOT its argument: it stays on the stack)
//   r  = [this+0xC]->vf72([this+0x18], id, 0);                       // call [vt+0x120] (vtable read BEFORE the global call): THREE stack arguments (the leftover zero is the third), RET 0xC; ECX = this[+0xC] re-read;
//                                                                    // EAX = this[+0x18] at the call; [this+0x18] is read AFTER the 0x004206E0 call
//   return r & 0xFFFFFF00;                                           // `xor al,al`: bits 8..31 are whatever the slot target left in EAX (this[+0x18] when it writes nothing)
//
// Nested-call shape (misreading risk): `push 0 ; push 0xDA5 ; push 0x6902F8 ; push 0 ; push eax ; call 0x004206E0` is a FOUR-argument call (callee RET 0x10); the leading `push 0` belongs to the
// slot-72 call that follows `push eax(id) ; push [this+0x18]`.
// Callee-EAX: the slot-72 target is an unknown class: naked preload thunk (EAX = [this+0x18]); 0x004206E0 starts with `mov eax,fs:[0]` (writes EAX), a plain call keeps its result.
// Globals: 0x006A8C64 (pointer, unchecked).
// Verified in the function lab (tests/lab/ZHitmanActionGeneric_CallBack.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,owner ; mov edx,vt ; mov eax,a ; push 0 ; push id ; push eax ; call [edx+0x120]       (EAX = a at the call; the callee pops its 12 bytes)
__declspec(naked) uint32_t __stdcall Generic_Call120(void* /*owner*/, uint32_t /*vt*/, uint32_t /*a*/, uint32_t /*id*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [esp + 8]
        mov  eax, [esp + 12]
        push 0
        push dword ptr [esp + 20]
        push eax
        call dword ptr [edx + 0x120]
        ret  16
    }
}
} // namespace

uint32_t __fastcall ZHitmanActionGeneric_CallBack(void* self, void* /*edx*/) {
    const uint32_t n = h2::rd<uint32_t>(self, 0x14);
    if (n == 0) return 0u;
    const uint32_t vt = h2::rd<uint32_t>(h2::rdp(self, 0x0C), 0);
    void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t id = h2::callThis<uint32_t>(0x004206E0, eng, n, 0u, 0x006902F8u, 0x00000DA5u);
    void* const owner = h2::rdp(self, 0x0C);
    const uint32_t a = h2::rd<uint32_t>(self, 0x18);
    return Generic_Call120(owner, vt, a, id) & 0xFFFFFF00u;
}

} // namespace h2::impl
