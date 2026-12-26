// ZHITMAN2 vtable slot 291 -- 0x0051F620 -- clear the byte at +0x1175, clear the dword at +0xD7A, and forward its arguments to 0x00481BA0.
//
//   uint32_t __thiscall ZHITMAN2_vf291(ZHITMAN2* this, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5);   // RET 20; EAX = the 0x00481BA0 result
//
// this->0x1175 = 0 (byte);   this->0xD7A = 0 (dword);
// return callThis(0x00481BA0, this, a1, a2, a3, a4, a5);     // __thiscall, RET 20: the original pushes a1, then the 16-byte record {a2, a3, a4, a5} built on the stack
//
// EAX AT THE RET is the 0x00481BA0 result, and that callee does not always write EAX: when the byte at (its this)+0x40D is non-zero it runs `mov al,[esi+0x40d]` and returns,
// i.e. EAX = (EAX AT ITS ENTRY & 0xFFFFFF00) | byte. The EAX at its entry is `a1` (the original loads a1 into EAX to push it and nothing touches EAX before the call). A plain C++ call
// cannot choose EAX, so the call goes through a small naked thunk that loads ECX = this and EAX = a1 first (CallThisEax5, same helper as ZLNKOBJ_vf140).
//
// The original compares `this+0xD7A` with the address of its own 4-byte stack slot and skips the dword clear only when they are equal (a compiler artifact of an inlined
// "x = 0" guard); a game object never sits on the stack, so the clear is unconditional here. That equal-address path cannot be driven in the lab (documented limit).
// The original saves ECX on its stack (`push ecx`, `pop ecx` after the call) and passes no pointer to it.
// Verified in the function lab (tests/lab/ZHITMAN2_vf291.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// __thiscall original with five stack arguments (args[0] is the first C argument, pushed last) and EAX preloaded:
//   push args[4..0] ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   (the callee pops the five arguments)
__declspec(naked) uint32_t __stdcall CallThisEax5(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, const uint32_t* args) {
    __asm {
        mov  edx, [esp + 16]
        push dword ptr [edx + 16]
        push dword ptr [edx + 12]
        push dword ptr [edx + 8]
        push dword ptr [edx + 4]
        push dword ptr [edx]
        mov  ecx, [esp + 28]
        mov  eax, [esp + 32]
        call dword ptr [esp + 24]
        ret  16
    }
}
} // namespace

uint32_t __fastcall ZHITMAN2_vf291(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5) {
    wr<uint8_t>(self, 0x1175, 0);
    wr<uint32_t>(self, 0xD7A, 0u);
    const uint32_t args[5] = {a1, a2, a3, a4, a5};
    return CallThisEax5(h2::resolveCall(0x00481BA0), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)), a1, args);
}

} // namespace h2::impl
