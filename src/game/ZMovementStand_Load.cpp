// ZMovementStand_Load -- 0x004584C0 -- load-game reader of ZMovementStand: loads the base part (0x00458160) and the three embedded members at +0xDC, +0x154, +0x1CC through their virtual method 3.
//
//   uint32_t __thiscall Load(void* this, void* stream);   // RET 4; EAX = (r & 0xFFFFFF00) | 1 (`mov al,1` after the last virtual call; r = that call's result)
//   0x00458160(this, stream)                              // thiscall RET 4, result ignored
//   member(+0xDC)->vtable[0x0C/4 = 3](stream) ; member(+0x154)->vtable[3](stream) ; r = member(+0x1CC)->vtable[3](stream)     // ECX = the member, one stack argument each (RET 4 per the balanced stack)
// The last virtual call goes through a naked preload thunk (callee-EAX rule: EAX = the member's vtable pointer at the call). The member classes are unknown (vtables read from this+0xDC etc.).
// Verified in tests/lab/ZMovementStand_Load.cpp.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,[esp+4](member) ; mov eax,[ecx] ; push [esp+8](stream) ; call [eax+0xC]
__declspec(naked) uint32_t __stdcall ZMovementStand_Load_Call3(void* /*member*/, void* /*stream*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push dword ptr [esp + 8]
        call dword ptr [eax + 0xC]
        ret  8
    }
}
} // namespace

uint32_t __fastcall ZMovementStand_Load(void* self, void* /*edx*/, void* stream) {
    h2::callThis<uint32_t>(0x00458160, self, (uint32_t)(uintptr_t)stream);
    h2::vcall<uint32_t>((uint8_t*)self + 0xDC, 3, (uint32_t)(uintptr_t)stream);
    h2::vcall<uint32_t>((uint8_t*)self + 0x154, 3, (uint32_t)(uintptr_t)stream);
    const uint32_t r = ZMovementStand_Load_Call3((uint8_t*)self + 0x1CC, stream);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
