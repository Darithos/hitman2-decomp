// ZMovementBase_CheckMovingSphereCollision -- 0x00458180 -- if the actor (this+4) has its collision flag set (byte at +0xB0F), copy its 3-dword position (+0x579) into the collision box
// (this+8, +0x48) and ask the box to sweep a sphere (0x00611600, ZCollisionBox::MovingSphereCollision) with the actor's radius block (+0x585).
//
//   uint32_t __thiscall CheckMovingSphereCollision(void* this, a1, a2, a3, a4);   // RET 0x10 (4 stack arguments)
//   actor = this[4];
//   if (actor->byte[0xB0F] == 0) return (entryEax & 0xFFFFFF00);                  // `xor al,al ; ret 0x10`: only AL is written
//   box = this[8]; box[0x48] = actor[0x579]; box[0x4C] = actor[0x57D]; box[0x50] = actor[0x581];
//   return 0x00611600(this[8] as ECX, a1, a2, a3, a4, this[4] + 0x585);            // thiscall on the box, FIVE stack args (a1 pushed last), RET 0x14; this[4] and this[8] are re-read
// EAX AT THE RET (callee-EAX rule): 0x00611600 ends in `mov al,[esp+0x74]` (the flag it was given in a1's low byte), i.e. it writes only AL, and the EAX at its entry is `a1` (the original
// loads a1 into EAX right before the last pushes). So the call goes through a naked thunk that enters it with EAX = a1; the early exit also leaves bits 8..31 of the caller's EAX (entryEax).
// Mock arity: 0x00611600's own `RET 0x14` (read at 0x00611A1B) = 5 stack args; the pushes are a4, this[4]+0x585, a3, a2, a1.
// Verified in tests/lab/ZMovementBase_CheckMovingSphereCollision.cpp.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov edx,fn ; mov ecx,box ; mov eax,a1 ; push a4 ; push ptr ; push a3 ; push a2 ; push a1 ; call edx   (stdcall wrapper, 8 arguments)
__declspec(naked) uint32_t __stdcall ZMovementBase_CheckMovingSphereCollision_Call(uintptr_t /*fn*/, void* /*box*/, uint32_t /*a1*/, uint32_t /*a2*/, uint32_t /*a3*/, uint32_t /*a4*/, uint32_t /*ptr*/) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 0x0C]
        push dword ptr [esp + 0x18]
        push dword ptr [esp + 0x20]
        push dword ptr [esp + 0x1C]
        push dword ptr [esp + 0x1C]
        push dword ptr [esp + 0x1C]
        call edx
        ret  0x1C
    }
}
} // namespace

uint32_t __fastcall ZMovementBase_CheckMovingSphereCollision(void* self, uint32_t entryEax, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4) {
    void* const actor = h2::rdp(self, 4);
    if (h2::rd<uint8_t>(actor, 0xB0F) == 0) return entryEax & 0xFFFFFF00u;
    void* const box = h2::rdp(self, 8);
    h2::wr<uint32_t>(box, 0x48, h2::rd<uint32_t>(actor, 0x579));
    h2::wr<uint32_t>(box, 0x4C, h2::rd<uint32_t>(actor, 0x57D));
    h2::wr<uint32_t>(box, 0x50, h2::rd<uint32_t>(actor, 0x581));
    const uint32_t ptr = (uint32_t)(uintptr_t)h2::rdp(self, 4) + 0x585u;
    return ZMovementBase_CheckMovingSphereCollision_Call(h2::resolveCall(0x00611600), h2::rdp(self, 8), a1, a2, a3, a4, ptr);
}

} // namespace h2::impl
