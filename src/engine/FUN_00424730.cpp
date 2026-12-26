// FUN_00424730 -- 0x00424730 -- destructor body of the global object at 0x006A8330 (called from its exit thunk 0x00424710): release the object stored at this+0x14 through the system interface.
//
//   uint32_t __thiscall FUN_00424730(void* this);     // plain RET, no stack argument (single caller 0x00424715: `mov ecx,0x6A8330 ; call`); EAX see below
//
//   sys = [0x006A8C64];                               // g_pSysInterface, the global is TESTED here
//   if (sys) {
//       sys.vf68(this->0x14);                          // call [vt+0x110], one stack argument (0x00414DB0, RET 4), EAX at the call = the vtable pointer
//       o = this->0x14;                                // re-read
//       if (o) o.vf0(1);                               // call [vt], one stack argument: scalar deleting destructor with flag 1, EAX at the call = o's vtable pointer (or the previous call's EAX when ...)
//   }
//   this->0x14 = 0;
//
// EAX AT THE RET: never written when the global is null (the CALLER's EAX comes back: `entryEax`, copied into EDX by the hook stub); otherwise the EAX of the last virtual call (slot 68's when
// the second load gives null, else slot 0's). Both slots are loaded pointers of unknown classes (0x00414DB0 itself returns without writing EAX when its argument is null), so both calls go
// through naked thunks that load ECX/EAX like the original.
// Global read: 0x006A8C64 (g_pSysInterface, pointer, tested for null). Verified in the function lab (tests/lab/FUN_00424730.cpp, EaxThunk). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov edx,o ; mov ecx,sys ; mov eax,[ecx] ; push edx ; call [eax+0x110]       (EAX = the vtable pointer at the call)
__declspec(naked) uint32_t __stdcall F4730_Call68(void* /*sys*/, void* /*o*/) {
    __asm {
        mov  edx, [esp + 8]
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push edx
        call dword ptr [eax + 110h]
        ret  8
    }
}
// mov ecx,o ; mov eax,[ecx] ; push 1 ; call [eax]                              (EAX = the vtable pointer at the call)
__declspec(naked) uint32_t __stdcall F4730_Call0(void* /*o*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push 1
        call dword ptr [eax]
        ret  4
    }
}
} // namespace

uint32_t __fastcall FUN_00424730(void* self, uint32_t entryEax) {
    uint32_t eax = entryEax;
    void* const sys = h2::gp(0x006A8C64);
    if (sys) {
        eax = F4730_Call68(sys, h2::rdp(self, 0x14));
        void* const o = h2::rdp(self, 0x14);
        if (o) eax = F4730_Call0(o);
    }
    h2::wr<uint32_t>(self, 0x14, 0u);
    return eax;
}

} // namespace h2::impl
