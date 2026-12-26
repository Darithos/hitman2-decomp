// FUN_00580260 -- 0x00580260 -- destroy the Scene script interface singleton (vtable slot 1 of the stored vtable 0x0065D968, data reference 0x0065D96C; no direct caller): clear its
// call-method table, delete the singleton through its virtual scalar deleting destructor, zero the global.
//
//   uint32_t __thiscall FUN_00580260(<ECX never read>, uint32_t /*unused*/);     // RET 4; the argument is never read
//
//   FUN_00580460(g = [0x006B5E64]);                    // call 0x00580460 with ECX = the global's value; it zeroes the table 0x006B5D98 + counter 0x006B5E60 and returns EAX = 0 (ignores ECX)
//   obj = [0x006B5E64];                                // RE-READ after the call
//   if (obj) obj->vf0(1);                              // `mov eax,[ecx] ; push 1 ; call [eax]`: slot 0 of the object's own vtable (the scalar deleting destructor, RET 4), entered with EAX = vtable pointer
//   [0x006B5E64] = 0;
//   return EAX;                                        // the LAST CALL's result: the virtual call's EAX when obj != 0, else 0x00580460's EAX (full 0 in the real function)
//
// Callee-EAX rule: the virtual call's EAX reaches the caller, and the slot target may return without writing EAX, so the call goes through a naked preload thunk that enters it with
// EAX = the vtable pointer, ECX = obj and the argument 1, exactly like the original (the lab mock is a naked pass-through that returns its entry EAX unchanged for part of the cases).
// Globals: 0x006B5E64 (read twice, written).
// Verified in the function lab (tests/lab/FUN_00580260.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, obj ; mov eax, [ecx] ; push 1 ; call [eax]   -- slot 0 of obj's vtable, RET 4, entered with EAX = the vtable pointer; the callee's EAX is returned untouched.
__declspec(naked) uint32_t __stdcall FUN_00580260_Vcall0Arg1(void* /*obj*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push 1
        call dword ptr [eax]
        ret  4
    }
}
} // namespace

uint32_t __fastcall FUN_00580260(void* /*ecx*/, void* /*edx*/, uint32_t /*unused*/) {
    uint32_t r = h2::callThis<uint32_t>(0x00580460, h2::gp(0x006B5E64));
    void* const obj = h2::gp(0x006B5E64);
    if (obj) r = FUN_00580260_Vcall0Arg1(obj);
    h2::gset<uint32_t>(0x006B5E64, 0u);
    return r;
}

} // namespace h2::impl
