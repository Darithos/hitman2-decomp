// FUN_00493DA0 -- 0x00493DA0 -- vtable method that forwards its SECOND argument to virtual slot 33 of this (`call [vt+0x84]`).
//
//   uint32_t __thiscall FUN_00493da0(void* this, uint32_t a1 /*ignored*/, uint32_t a2);   // RET 8; EAX = the slot-33 result
//
//   mov edx,[esp+8] ; mov eax,[ecx] ; push edx ; call [eax+0x84] ; ret 8
//   return this.vf33(a2);                 // ECX = this, one stack argument (the slot targets read in two classes end in RET 4: 0x0048FE80, 0x00496E70), the first argument is never read
//
// Referenced only from vtables (data xrefs 0x0064C1A0, 0x0064C670, 0x0064C6F8, 0x0064C780, 0x0064C890): no direct caller.
// Callee-EAX (R1): EAX at the call is the vtable pointer (`mov eax,[ecx]`), EDX = a2; a derived class may override slot 33 and return without writing EAX, so the call goes through a
// naked preload thunk that enters the callee exactly like the original (ECX = this, EAX = vtable pointer, EDX = a2, [esp+4] = a2).
// Verified in the function lab (tests/lab/FUN_00493da0.cpp), slot 33 mocked with a naked EAX pass-through. Not hooked into the game.
#include <cstdint>

namespace h2::impl {

namespace {
// mov ecx,[esp+4] ; mov edx,[esp+8] ; mov eax,[ecx] ; push edx ; call [eax+0x84]   (the target pops the pushed argument)
__declspec(naked) uint32_t __stdcall F3DA0_Call33(void* /*obj*/, uint32_t /*a2*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [esp + 8]
        mov  eax, [ecx]
        push edx
        call dword ptr [eax + 84h]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_00493da0(void* self, void* /*edx*/, uint32_t /*a1*/, uint32_t a2) {
    return F3DA0_Call33(self, a2);
}

} // namespace h2::impl
