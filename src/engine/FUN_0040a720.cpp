// FUN_0040a720 -- 0x0040A720 -- actions.cpp: free the object at this+8, free every entry the enumerator at this+0x11 hands out (vf20), then delete the enumerator (the field is NOT cleared).
//
//   uint32_t __thiscall FUN_0040a720(void* this);   // plain RET, no stack argument; EAX = the last call result (see below), 0 when this+8 == 0 and this+0x11 == 0
//
//   p = [this+8];  eax = 0;  if (p != 0) eax = free_0x004029D0(p);          // 0x004029D0: __cdecl, one argument (RET, caller add esp,4); EAX at the call = p (pushed from EAX)
//   e = [this+0x11];
//   if (e != 0) {
//       e.vf18(&buf);                                                      // call [vt+0x48], one stack arg (12-byte local, `sub esp,0xC`), result ignored
//       r = [this+0x11].vf20(&buf);                                        // call [vt+0x50], one stack arg; EAX at the call = the vtable pointer (naked thunk)
//       while (dword buf[0] != 0) {
//           if (r != 0) free_0x004029D0(r);
//           r = [this+0x11].vf20(&buf);
//       }
//       eax = r;
//       e = [this+0x11];  if (e != 0) eax = e.vf0(1);                      // deleting destructor: call [vt+0], one stack arg 1; EAX at the call = the vtable pointer (naked thunk)
//   }
//   return eax;
//
// Callee-EAX (R1): the last call before the `ret` can be the deleting destructor, a vf20 call (which may leave EAX untouched) or 0x004029D0 (a virtual call of the allocator object or a tail jump into the
// CRT: not proven to write EAX on every path): every one of them is entered through a naked thunk with the original's EAX (p / r / [e]) and mocked by naked pass-throughs in the lab.
// Slots: the enumerator's (this+0x11) slots 0 / 18 / 20, class not known (slot = offset/4), mock arity from the pushes. Frame room: the original's 12 bytes (R2); the mocks fill all 12.
// pad 0x0040A75C (4 bytes, `lea esp,[esp]`, loop alignment): skipped.
// Verified in the function lab (tests/lab/FUN_0040a720.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov eax,p ; push eax ; call fn ; add esp,4   (cdecl one-argument callee entered with EAX = its argument, as `push eax ; call` does)
__declspec(naked) uint32_t __stdcall A720_Free(uint32_t /*p*/, uintptr_t /*fn*/) {
    __asm {
        mov  edx, [esp + 8]
        mov  eax, [esp + 4]
        push eax
        call edx
        add  esp, 4
        ret  8
    }
}
// mov ecx,obj ; mov eax,[ecx] ; push buf ; call [eax+0x50]   (EAX = the vtable pointer at the call)
__declspec(naked) uint32_t __stdcall A720_Call20(void* /*obj*/, void* /*buf*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push dword ptr [esp + 8]
        call dword ptr [eax + 0x50]
        ret  8
    }
}
// mov ecx,obj ; mov eax,[ecx] ; push 1 ; call [eax]   (EAX = the vtable pointer at the call)
__declspec(naked) uint32_t __stdcall A720_CallDtor(void* /*obj*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push 1
        call dword ptr [eax]
        ret  4
    }
}
} // namespace

uint32_t __fastcall FUN_0040a720(void* self, void* /*edx*/) {
    uint8_t buf[0xC];
    uint32_t eax = 0u;
    const uint32_t p = h2::rd<uint32_t>(self, 8);
    if (p != 0u) eax = A720_Free(p, h2::resolveCall(0x004029D0));
    void* e = h2::rdp(self, 0x11);
    if (e != nullptr) {
        h2::vcall<uint32_t>(e, 18, static_cast<void*>(buf));
        uint32_t r = A720_Call20(h2::rdp(self, 0x11), buf);
        while (h2::rd<uint32_t>(buf, 0) != 0u) {
            if (r != 0u) A720_Free(r, h2::resolveCall(0x004029D0));
            r = A720_Call20(h2::rdp(self, 0x11), buf);
        }
        eax = r;
        e = h2::rdp(self, 0x11);
        if (e != nullptr) eax = A720_CallDtor(e);
    }
    return eax;
}

} // namespace h2::impl
