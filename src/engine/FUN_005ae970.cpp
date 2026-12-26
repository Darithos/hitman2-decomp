// FUN_005ae970 -- 0x005AE970 -- vtable slot 4 (0x0065EFC0) of the class with vtable 0x0065EFB0: release the owned object at +0x1C.
//
//   uint32_t __thiscall FUN_005ae970(void* this);                    // plain RET, no stack argument; EAX = see below
//
//   if ((o = [this+0x1C]) != 0) { o->vf0(1); [this+0x1C] = 0; }     // call [vt+0], one stack argument (scalar deleting destructor, RET 4), ECX = o, EAX at the call = the vtable pointer
//
// EAX AT THE RET (R1, callee-EAX): never written by the function itself: it is the caller's EAX (`entryEax`, the hook stub passes it in EDX) when [this+0x1C] is null, else whatever the
// virtual call leaves (the callee may return without writing EAX, then it is the vtable pointer it was entered with): the call goes through a naked thunk that loads ECX/EAX like the original.
// Verified in the function lab (tests/lab/FUN_005ae970.cpp: naked EAX pass-through mock; EaxThunk). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov ecx,[esp+4](obj) ; mov eax,[ecx] ; push 1 ; call [eax]      (EAX = the vtable pointer at the call)
__declspec(naked) uint32_t __stdcall F970_Call0(void* /*obj*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push 1
        call dword ptr [eax]
        ret  4
    }
}
} // namespace

uint32_t __fastcall FUN_005ae970(void* self, uint32_t entryEax) {
    void* const owned = h2::rdp(self, 0x1C);
    if (!owned) return entryEax;
    const uint32_t r = F970_Call0(owned);
    h2::wr<uint32_t>(self, 0x1C, 0u);
    return r;
}

} // namespace h2::impl
