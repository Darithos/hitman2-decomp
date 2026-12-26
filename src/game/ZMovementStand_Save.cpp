// ZMovementStand_Save -- 0x00458470 -- save-game writer of ZMovementStand: saves the base part (0x00458140) and the three embedded members at +0xDC, +0x154, +0x1CC through their virtual method 2.
//
//   uint32_t __thiscall Save(void* this, void* stream);   // RET 4; EAX = (r & 0xFFFFFF00) | 1 (`mov al,1` after the last virtual call; r = that call's result)
//   0x00458140(this, stream)                              // thiscall RET 4, result ignored
//   member(+0xDC)->vtable[0x08/4 = 2](stream) ; member(+0x154)->vtable[2](stream) ; r = member(+0x1CC)->vtable[2](stream)     // ECX = the member, one stack argument each (RET 4 per the balanced stack)
// The last virtual call goes through a naked preload thunk (callee-EAX rule: EAX = the member's vtable pointer at the call). The member classes are unknown (vtables read from this+0xDC etc.).
// Verified in tests/lab/ZMovementStand_Save.cpp.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,[esp+4](member) ; mov eax,[ecx] ; push [esp+8](stream) ; call [eax+8]
__declspec(naked) uint32_t __stdcall ZMovementStand_Save_Call2(void* /*member*/, void* /*stream*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push dword ptr [esp + 8]
        call dword ptr [eax + 8]
        ret  8
    }
}
} // namespace

uint32_t __fastcall ZMovementStand_Save(void* self, void* /*edx*/, void* stream) {
    h2::callThis<uint32_t>(0x00458140, self, (uint32_t)(uintptr_t)stream);
    h2::vcall<uint32_t>((uint8_t*)self + 0xDC, 2, (uint32_t)(uintptr_t)stream);
    h2::vcall<uint32_t>((uint8_t*)self + 0x154, 2, (uint32_t)(uintptr_t)stream);
    const uint32_t r = ZMovementStand_Save_Call2((uint8_t*)self + 0x1CC, stream);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
