// ZPathfinder3 vtable slot 130 -- 0x0059AF70 -- forward to the nested object's 0x0059BC90 when the byte at +0x31 is set, else call the global handler [0x006A8C88] (INT3 when it is null).
//
//   uint32_t __thiscall ZPathfinder3_vf130(ZPathfinder3* this, uint32_t a1, uint32_t a2, uint32_t a3);        // RET 12
//
//   if (this[+0x31] != 0)                                   // mov al,[ecx+0x31]; test al,al
//       return 0x0059BC90(this->[+0x64], a1, a2, a3);       // TAIL JUMP (jmp): ECX = [this+0x64], the same three stack arguments (a3 is re-stored in place, unobservable),
//                                                           //   EAX = a3 at the jmp (mov eax,[esp+0xc] is the last write); the callee's RET 12 returns to OUR caller
//   h = [0x006A8C88];                                       // g_pInt3Handler, read once
//   if (h) { r = h(); return r & 0xFFFFFF00; }              // `call eax` (EAX = h, ECX = this at the call, no stack arguments), then `xor al,al`: the upper 24 bits of the handler's EAX are returned
//   INT3;                                                   // h == null: the function ends with INT3 (EAX = 0 here); nothing after it belongs to this function
//
// EAX AT THE RET: path 1 = the callee's EAX (0x0059BC90: its early `xor al,al` exits leave EAX=0 after `test eax,eax`; the last path returns the result of 0x0059BD90, so the callee can
// leave the EAX it had at ITS entry: that is why the call goes through a naked thunk that loads EAX = a3 like the original's jmp), path 2 = (handler EAX & 0xFFFFFF00), where the handler
// may leave EAX untouched = h (naked helper with EAX = h as in the original), path 3 = never returns normally in the game (INT3 debug break); the lab resumes it as a `ret 12` with EAX = 0.
// Unchecked by the lab: the real callee 0x0059BC90 and the real handler (both mocked), what the CPU does after a real INT3 (no debugger: the game crashes there in the original too).
// Verified in the function lab (tests/lab/ZPathfinder3_vf130.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov edx,fn ; mov ecx,ecxv ; mov eax,eaxIn ; push a3,a2,a1 ; call edx   -- an original __thiscall callee with three stack arguments (RET 12) that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZPathfinder3_vf130_CallEax3(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2, uint32_t a3) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        push dword ptr [esp + 24]       // a3
        push dword ptr [esp + 24]       // a2
        push dword ptr [esp + 24]       // a1
        call edx
        ret  24
    }
}
// mov ecx,this ; mov eax,h ; test eax,eax ; jz int3 ; call eax ; xor al,al ; ret   /   int3   (ECX = this at the call, as in the original)
__declspec(naked) uint32_t __stdcall ZPathfinder3_vf130_Handler(uint32_t h, void* self) {
    __asm {
        mov  ecx, [esp + 8]
        mov  eax, [esp + 4]
        test eax, eax
        jz   L_int3
        call eax
        xor  al, al
        ret  8
    L_int3:
        int  3
        ret  8
    }
}
} // namespace

uint32_t __fastcall ZPathfinder3_vf130(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    if (h2::rd<uint8_t>(self, 0x31) != 0) {
        return ZPathfinder3_vf130_CallEax3(h2::resolveCall(0x0059BC90), h2::rd<uint32_t>(self, 0x64), a3, a1, a2, a3);
    }
    return ZPathfinder3_vf130_Handler(h2::g<uint32_t>(0x006A8C88), self);
}

} // namespace h2::impl
