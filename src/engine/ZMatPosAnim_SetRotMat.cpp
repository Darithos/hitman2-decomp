// ZMatPosAnim::SetRotMat -- 0x004B6280 -- copy a 3x3 float matrix (36 bytes) from the argument to this+0xBD with 0x005C2080.
//
//   uint32_t __thiscall ZMatPosAnim_SetRotMat(ZMatPosAnim* this, const float* mat);   // RET 4; EAX = the CALLER'S EAX (never written, see below): `entryEax`
//
//   mov edx,[esp+4] ; add ecx,0xBD ; call 0x005C2080 ; ret 4
//   0x005C2080 = true register convention: ECX = destination, EDX = source, plain RET, no stack argument; `push esi ; push edi ; mov edi,ecx ; mov ecx,9 ; mov esi,edx ; rep movsd ; pop edi ;
//   pop esi ; ret`: it copies 9 dwords and NEVER writes EAX. So this function never writes EAX either: its EAX at the RET is the EAX the caller had at entry (callers: vtable only).
// Convention: ECX = this, EDX is only a scratch (written before the call, never read), one stack argument, RET 4 -> `__fastcall(self, entryEax, mat)` with the entry EAX in the dummy
// second parameter (the hook stub passes the caller's EAX in EDX for parameters named `entryEax`). The callee is entered through a naked thunk that loads EAX with entryEax, ECX, EDX like
// the original (the lab mock is a naked pass-through that returns its entry EAX) and returns whatever EAX the callee leaves.
// Verified in the function lab (tests/lab/ZMatPosAnim_SetRotMat.cpp; EaxThunk, callee mocked). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ESI is callee-saved here: it carries the (lab-resolvable) callee address so that EAX/ECX/EDX can hold the original's values at the call.
__declspec(naked) uint32_t __stdcall ZMatPosAnim_SetRotMat_Call(uintptr_t /*fn*/, void* /*dst*/, const void* /*src*/, uint32_t /*eaxIn*/) {
    __asm {
        push esi
        mov  esi, [esp + 8]
        mov  ecx, [esp + 12]
        mov  edx, [esp + 16]
        mov  eax, [esp + 20]
        call esi
        pop  esi
        ret  16
    }
}
} // namespace

uint32_t __fastcall ZMatPosAnim_SetRotMat(void* self, uint32_t entryEax, const void* mat) {
    return ZMatPosAnim_SetRotMat_Call(h2::resolveCall(0x005C2080), static_cast<uint8_t*>(self) + 0xBD, mat, entryEax);
}

} // namespace h2::impl
