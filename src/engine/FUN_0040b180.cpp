// FUN_0040b180 -- 0x0040B180 -- actions.cpp: release everything the enumerator object at this+0x4E holds, then delete the enumerator and clear the field.
//
//   uint32_t __thiscall FUN_0040b180(void* this);   // plain RET, no stack argument; EAX = the caller's EAX when this+0x4E == 0, else 0, else the result of the enumerator's deleting destructor
//
//   e = [this+0x4E];  if (e == 0) return entryEax;           // `jz` straight to the epilogue: EAX untouched -> second parameter entryEax
//   e.vf18(&buf);                                             // call [vt+0x48], one stack arg (12-byte local, `sub esp,0xC`), result ignored
//   for (x = [this+0x4E].vf21(&buf); x != 0; x = [this+0x4E].vf21(&buf)) {   // call [vt+0x54], one stack arg; [this+0x4E] re-read before each call
//       p = [x];  if (p != 0) cdecl_0x004029D0(p);            // 0x004029D0: __cdecl, one argument (RET, caller add esp,4)
//   }
//   e = [this+0x4E];  r = 0;                                  // EAX = 0 here (the loop ended on a 0 vf21 result)
//   if (e != 0) r = e.vf0(1);                                 // deleting destructor: call [vt+0], one stack arg 1; EAX at the call = the vtable pointer (naked thunk, callee-EAX rule)
//   [this+0x4E] = 0;  return r;
//
// Slots are those of the vtable of the object stored at this+0x4E (an enumerator class, not known: slot = offset/4); mock arity from the pushes.
// Callee-EAX: the deleting destructor is a virtual callee whose result reaches EAX: called through a naked thunk that enters it with EAX = [e] like the original.
// Frame room: the original's 0xC bytes (R2); the mocks fill all 12.
// Verified in the function lab (tests/lab/FUN_0040b180.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,[ecx] ; push 1 ; call [eax]   (EAX = the vtable pointer at the call)
__declspec(naked) uint32_t __stdcall B180_CallDtor(void* /*obj*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push 1
        call dword ptr [eax]
        ret  4
    }
}
} // namespace

uint32_t __fastcall FUN_0040b180(void* self, uint32_t entryEax) {
    void* e = h2::rdp(self, 0x4E);
    if (e == nullptr) return entryEax;
    uint8_t buf[0xC];
    h2::vcall<uint32_t>(e, 18, static_cast<void*>(buf));
    e = h2::rdp(self, 0x4E);
    void* x = reinterpret_cast<void*>(h2::vcall<uint32_t>(e, 21, static_cast<void*>(buf)));
    while (x != nullptr) {
        void* const p = h2::rdp(x, 0);
        if (p != nullptr) h2::callCdecl<uint32_t>(0x004029D0, p);
        e = h2::rdp(self, 0x4E);
        x = reinterpret_cast<void*>(h2::vcall<uint32_t>(e, 21, static_cast<void*>(buf)));
    }
    uint32_t r = 0u;
    e = h2::rdp(self, 0x4E);
    if (e != nullptr) r = B180_CallDtor(e);
    h2::wr<uint32_t>(self, 0x4E, 0u);
    return r;
}

} // namespace h2::impl
