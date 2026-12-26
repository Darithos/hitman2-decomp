// ZTARGET_SetMatPosGeom -- 0x0046FB50 -- (callers 0x00470FD4, 0x00471277, 0x00470F63, 0x004800BE, 0x00484533: `mov ecx,esi ; push x3 ; call`) set the target's matrix/position through
// 0x0046FB70 (a1, a2) and then store the third argument at this+0x39.
//
//   uint32_t __thiscall ZTARGET_SetMatPosGeom(void* this, uint32_t a1, uint32_t a2, uint32_t a3);   // RET 0xC; EAX = the result of 0x0046FB70 (see below)
//
//   r = 0x0046FB70(this, a1, a2);        // __thiscall, TWO stack arguments (RET 8, reads ECX); the original loads a2 = [esp+8] BEFORE it pushes ESI and a1 after it, then pushes a2, a1
//   [this+0x39] = a3;                    // raw dword store at an odd offset
//   return r;                            // nothing touches EAX after the call (EDX is used for a3)
//
// Callee-EAX: 0x0046FB70 (read: `mov eax,[esp+0xC]` before both of its `ret 8`; the second path also `mov eax,[eax+8]`) writes all of EAX on every path (a2 itself when it is null,
// else the dword at a2+8). To follow the strict rule anyway the call goes through a naked thunk that enters the callee with the original's EAX = a2 (`mov eax,[esp+8]` is the last
// write to EAX before the call), and the lab mock is a naked EAX pass-through that sometimes returns its entry EAX.
// Verified in the function lab (tests/lab/ZTARGET_SetMatPosGeom.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push b ; push a ; mov ecx,ecxv ; mov eax,eaxIn ; call fn   (the callee pops the two arguments)
__declspec(naked) uint32_t __stdcall SetMatPosGeom_CallEax2(uintptr_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*eaxIn*/, uint32_t /*a*/, uint32_t /*b*/) {
    __asm {
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        mov  ecx, [esp + 16]
        mov  eax, [esp + 20]
        call dword ptr [esp + 12]
        ret  20
    }
}
} // namespace

uint32_t __fastcall ZTARGET_SetMatPosGeom(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    const uint32_t r = SetMatPosGeom_CallEax2(h2::resolveCall(0x0046FB70), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)), a2, a1, a2);
    h2::wr<uint32_t>(self, 0x39, a3);
    return r;
}

} // namespace h2::impl
