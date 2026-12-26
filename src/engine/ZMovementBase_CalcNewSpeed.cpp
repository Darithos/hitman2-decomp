// ZMovementBase_CalcNewSpeed -- 0x004583A0 -- ZMovementBase::CalcNewSpeed(float const* a1, float const* a2, float* a3, float* a4): the base implementation outputs a zero speed: clear the two
// output vectors (three dwords each). Called by CalcNewSpeed 0x0052AD34 (`mov ecx,esi ; push ebp ; push edi ; push ecx ; push edx ; call`) and through vtable slots.
//
//   uint32_t __thiscall ZMovementBase_CalcNewSpeed(void* this, const float* a1, const float* a2, float* a3, float* a4);   // RET 0x10; EAX = a3 (`mov eax,[esp+0xC]`, all of EAX)
//
//   a4[0..2] = 0 (first) ; a3[0..2] = 0 ; return a3          // ECX is not read (it is zeroed and used as the source of the zero stores)
//
// a1 and a2 are not used. The PS2 twin shows the same two zero-fills.
// Verified in the function lab (tests/lab/ZMovementBase_CalcNewSpeed.cpp), with overlapping / equal output pointers. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZMovementBase_CalcNewSpeed(void* /*self*/, void* /*edx*/, const void* /*a1*/, const void* /*a2*/, void* a3, void* a4) {
    h2::wr<uint32_t>(a4, 0x0, 0u);
    h2::wr<uint32_t>(a4, 0x4, 0u);
    h2::wr<uint32_t>(a4, 0x8, 0u);
    h2::wr<uint32_t>(a3, 0x0, 0u);
    h2::wr<uint32_t>(a3, 0x4, 0u);
    h2::wr<uint32_t>(a3, 0x8, 0u);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(a3));
}

} // namespace h2::impl
