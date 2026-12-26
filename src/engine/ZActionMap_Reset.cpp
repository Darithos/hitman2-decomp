// ZActionMap_Reset -- 0x00409CE0 -- walk the iterable object at [this+0x1D] and run 0x0040BC20 on the second dword of every element whose first dword is 0.
//
//   uint32_t __thiscall ZActionMap_Reset(void* this);             // plain RET, no stack argument; EAX = the caller's EAX when [this+0x1D] == 0, else the last iterator result
//
//   it = [this+0x1D] ; if (it == 0) return entryEax ;
//   char buf[12] ;                                                // the original's 12-byte local frame (`sub esp,0xc`), written by the iterator slots
//   it->vf18(buf) ;                                               // `call [eax+0x48]`, one stack argument: begin
//   e = [this+0x1D]->vf20(buf) ;                                  // `call [eax+0x50]`, one stack argument: next element (re-reads [this+0x1D] and its vtable), result in EAX
//   while ([buf] != 0) {                                          // `mov ecx,[esp+4] ; test ecx,ecx`: the iterator state's first dword
//       if (e && [e] == 0) 0x0040BC20([e+4]) ;                    // __thiscall (ECX = [e+4]), no stack argument, plain RET
//       e = [this+0x1D]->vf20(buf) ;
//   }
//   return e ;                                                    // the last vf20 result (full EAX)
//   slots are displacement/4 of the iterator object's own vtable (the function stores no vtable).
//
// EAX rule: when [this+0x1D] == 0 the function never writes EAX: second parameter `entryEax`. The vf20 results reach EAX at the RET, and the original enters every vf20 call with EAX = the
// vtable pointer (`mov eax,[ecx]`), so those calls go through a naked preload thunk and the lab mock is a naked EAX pass-through. The vf18 result and the 0x0040BC20 result never reach EAX
// (overwritten by the next vf20 call). Pad 00409CE0@00409D0C: `lea esp,[esp]` (4 bytes, executed on the fall-through into the loop head) is not reproduced here.
// Verified in the function lab (tests/lab/ZActionMap_Reset.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,[esp+4] ; mov eax,[ecx] ; push [esp+8] ; call [eax+0x50]   (EAX = the vtable pointer at the call)
__declspec(naked) uint32_t __stdcall ZAMR_CallV20(void* /*it*/, void* /*buf*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [ecx]
        push dword ptr [esp + 8]
        call dword ptr [eax + 50h]
        ret  8
    }
}
} // namespace

uint32_t __fastcall ZActionMap_Reset(void* self, uint32_t entryEax) {
    if (h2::rdp(self, 0x1D) == nullptr) return entryEax;
    uint8_t buf[12];
    h2::vcall<uint32_t>(h2::rdp(self, 0x1D), 18, (void*)buf);
    uint32_t e = ZAMR_CallV20(h2::rdp(self, 0x1D), buf);
    while (h2::rd<uint32_t>(buf, 0) != 0u) {
        if (e != 0u && h2::rd<uint32_t>((void*)(uintptr_t)e, 0) == 0u) h2::callThis<uint32_t>(0x0040BC20, h2::rdp((void*)(uintptr_t)e, 4));
        e = ZAMR_CallV20(h2::rdp(self, 0x1D), buf);
    }
    return e;
}

} // namespace h2::impl
