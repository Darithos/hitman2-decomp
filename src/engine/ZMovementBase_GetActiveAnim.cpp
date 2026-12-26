// ZMovementBase_GetActiveAnim -- 0x004583E0 -- ZMovementBase::GetActiveAnim(AnimHeader**, float const*, float const*, float const*, float const*): the base implementation returns the field this+0xC.
// The five stack arguments are not used. Referenced from vtables only (data refs 0x0064664C, 0x0065981C), no direct caller.
//
//   float __thiscall ZMovementBase_GetActiveAnim(void* this, void* a1, const float* a2, const float* a3, const float* a4, const float* a5);   // RET 0x14; the result is in ST0 (`fld dword [ecx+0xC]`)
//
// The PS2 twin returns `param_1[3]` (this+0xC) as an AnimHeader pointer: on PC the field is loaded with FLD, so it is returned as a float in ST0 (a signalling NaN comes back quieted, as FLD does);
// EAX is not written (the caller's EAX stays). `float` return, so the compiler leaves the FLD result in ST0. The tag of ST0 after the call is compared by the lab.
// Verified in the function lab (tests/lab/ZMovementBase_GetActiveAnim.cpp), bit patterns compared (incl. NaNs). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

float __fastcall ZMovementBase_GetActiveAnim(void* self, void* /*edx*/, void* /*a1*/, const void* /*a2*/, const void* /*a3*/, const void* /*a4*/, const void* /*a5*/) {
    return h2::rd<float>(self, 0xC);
}

} // namespace h2::impl
