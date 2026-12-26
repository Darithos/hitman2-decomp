// STimeSliceControl_SetStartTime -- 0x00598BA0 -- STimeSliceControl::SetStartTime() (timeslicing.cpp): store the result of a system-interface call (called with the string table address 0x006965AC and 0x23) at this+0.
//
//   uint32_t __thiscall STimeSliceControl_SetStartTime(void* this);     // plain RET, no stack argument; EAX = the result of the virtual call (all of EAX returned, the last `mov [esi],eax` keeps it)
//
//   sys = [0x006A8C64];                                 // g_pSysInterface: global POINTER, read unchecked
//   r = sys->vtable[0x12C/4 = 75](sys /*ECX*/, 0x006965AC, 0x23);       // `mov eax,[ecx] ; push 0x23 ; push 0x6965AC ; call [eax+0x12C]`: thiscall, two stack arguments (the later push is the first argument)
//   [this] = r;  return r;
//
// Slot 75 is read from the vtable of the object the global points at (the vtable address is stored by that object's constructor, not here): slot = 0x12C / 4 of that object's own table.
// Callee-EAX: the receiver is any system-interface class and the original calls it with EAX = the object's vtable pointer; a callee that leaves EAX unwritten would hand that back, so the call
// goes through a naked thunk that enters it with ECX = object and EAX = [ecx] (the lab mock is a naked pass-through).
// Verified in the function lab (tests/lab/STimeSliceControl_SetStartTime.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

using h2::wr;

namespace {
// mov ecx, obj ; mov eax, [ecx] ; push 0x23 ; push 0x006965AC ; call [eax+0x12C]
__declspec(naked) uint32_t __stdcall STimeSliceControl_SetStartTime_VcallEax(void* /*obj*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [ecx]
        push 0x23
        push 0x006965AC
        call dword ptr [eax + 0x12C]
        ret  4
    }
}
} // namespace

uint32_t __fastcall STimeSliceControl_SetStartTime(void* self, void* /*edx*/) {
    void* const sys = h2::gp(0x006A8C64);
    const uint32_t r = STimeSliceControl_SetStartTime_VcallEax(sys);
    wr<uint32_t>(self, 0x0, r);
    return r;
}

} // namespace h2::impl
