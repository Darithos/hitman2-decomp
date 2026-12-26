// FUN_004a3470 -- 0x004A3470 -- vtable method (slot 27 of the event class with vtable 0x0064DBF8): call vf127(1) on this->0x6E when it is set.
//
//   uint32_t __thiscall FUN_004a3470(void* this);   // no stack argument, plain RET; EAX = see below
//
//   o = this->0x6E;  if (o == 0) return <caller's EAX>;                // `mov ecx,[ecx+0x6e]; test ecx,ecx; jz ret`: EAX never written on this path
//   return o.vf127(1);                                                // `mov eax,[ecx]; push 1; call [eax+0x1FC]`: the callee's result, entered with EAX = o's vtable pointer
//
// EAX (R1): `entryEax` is the second parameter and is returned on the null path. The virtual call (o is a loaded pointer: any class) goes through a naked thunk that enters it with
// EAX = the vtable pointer, and its result is returned unchanged (the callee may return without writing EAX).
// Verified in the function lab (tests/lab/FUN_004a3470.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,[ecx] ; push 1 ; call [eax+0x1FC]
__declspec(naked) uint32_t __stdcall FA3470_Call127(void* /*obj*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push 1
        call dword ptr [eax + 0x1FC]
        ret  4
    }
}
} // namespace

uint32_t __fastcall FUN_004a3470(void* self, uint32_t entryEax) {
    void* const obj = h2::rdp(self, 0x6E);
    if (obj == nullptr) return entryEax;
    return FA3470_Call127(obj);
}

} // namespace h2::impl
