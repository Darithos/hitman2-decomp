// ZInputActions_GetActionMap -- 0x00409000 -- find the element of the iterable object at [this+0x121C] whose dword at +0x19 equals `key`.
//
//   uint32_t __thiscall ZInputActions_GetActionMap(void* this, uint32_t key);   // RET 4; EAX = the element pointer found, else 0
//
//   it = [this+0x121C] ; if (it == 0) return 0 ;
//   char buf[12] ;                                                // the original's 12-byte local frame (`sub esp,0xc`), written by the iterator slots
//   it->vf18(buf) ;                                               // `call [eax+0x48]`, one stack argument: begin
//   e = [this+0x121C]->vf20(buf) ;                                // `call [eax+0x50]`, one stack argument: next element (re-reads [this+0x121C] and its vtable)
//   while ([buf] != 0) {                                          // the iterator state's first dword: 0 = exhausted
//       if ([e+0x19] == key) return e ;                           // e is dereferenced unchecked
//       e = [this+0x121C]->vf20(buf) ;
//   }
//   return 0 ;
//   slots are displacement/4 of the iterator object's own vtable (the function stores no vtable).
//
// EAX rule: the vf20 result is returned when it matches, so the call (entered by the original with EAX = the vtable pointer, `mov eax,[ecx]`) goes through a naked preload thunk and the lab mock
// is a naked EAX pass-through. The vf18 result never reaches EAX.
// Verified in the function lab (tests/lab/ZInputActions_GetActionMap.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,[esp+4] ; mov eax,[ecx] ; push [esp+8] ; call [eax+0x50]   (EAX = the vtable pointer at the call)
__declspec(naked) uint32_t __stdcall ZIAGAM_CallV20(void* /*it*/, void* /*buf*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [ecx]
        push dword ptr [esp + 8]
        call dword ptr [eax + 50h]
        ret  8
    }
}
} // namespace

uint32_t __fastcall ZInputActions_GetActionMap(void* self, void* /*edx*/, uint32_t key) {
    if (h2::rdp(self, 0x121C) == nullptr) return 0u;
    uint8_t buf[12];
    h2::vcall<uint32_t>(h2::rdp(self, 0x121C), 18, (void*)buf);
    uint32_t e = ZIAGAM_CallV20(h2::rdp(self, 0x121C), buf);
    while (h2::rd<uint32_t>(buf, 0) != 0u) {
        if (h2::rd<uint32_t>((void*)(uintptr_t)e, 0x19) == key) return e;
        e = ZIAGAM_CallV20(h2::rdp(self, 0x121C), buf);
    }
    return 0u;
}

} // namespace h2::impl
