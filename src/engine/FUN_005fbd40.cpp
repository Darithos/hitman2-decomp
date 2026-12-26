// FUN_005fbd40 -- 0x005FBD40 -- base destructor body: restore the vtable 0x0066228C and Release() the COM object at this+4 when there is one.
//
//   uint32_t __thiscall FUN_005fbd40(void* this);         // plain RET, no stack argument (callers 0x005FBD23, 0x005FBE52, 0x005FC1C6 (tail jmp), SEH unwind 0x00639F93: `mov ecx,this ; call`)
//
//   [this] = 0x0066228C ;
//   if (o = [this+4]) o->vf2(o);               // call [vt+8] with ONE stack argument (`push ecx` = o; COM Release, __stdcall, the callee pops it); ECX = o as well
//   return EAX ;
// EAX AT THE RET: when [this+4] is null nothing writes EAX, so the CALLER's EAX comes back (`entryEax`); otherwise the virtual callee's result, entered with EAX = the vtable pointer
// (`mov eax,[ecx]`): naked preload thunk (callee-EAX rule).
// Verified in the function lab (tests/lab/FUN_005fbd40.cpp; EaxThunk, naked EAX pass-through mock). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,[ecx] ; push ecx ; call [eax+8]      (EAX = the vtable pointer at the call)
__declspec(naked) uint32_t __stdcall F5D40_Call2(void* /*obj*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [ecx]
        push ecx
        call dword ptr [eax + 8]
        ret  4
    }
}
} // namespace

uint32_t __fastcall FUN_005fbd40(void* self, uint32_t entryEax) {
    h2::wr<uint32_t>(self, 0, 0x0066228Cu);
    void* o = h2::rdp(self, 4);
    if (!o) return entryEax;
    return F5D40_Call2(o);
}

} // namespace h2::impl
