// LINKSORTTIMEPRIOREFTAB::SetTime -- 0x005AFB60 -- (data ref 0x0065F1B4: slot 35 of the vtable at 0x0065F128) store a time into a table element by re-sorting it: call the class's own "set sort
// fields" method (slot 34) with the element, the new time and the element's current priority field.
//
//   uint32_t __thiscall LINKSORTTIMEPRIOREFTAB_SetTime(void* this, void* pRef, uint32_t time);       // RET 8; EAX = the vf34 result
//
//   p = [pRef + this->EleSize*4 - 0xC];               // read BEFORE the call, from the element block (EleSize = [this+0x18], read once); the dword just above the time field
//   return this->vf34(pRef, time, p);                  // call [vt+0x88]: THREE stack arguments (pushed as p, time, pRef: the slot target 0x005AFB10 ends in RET 0xC); ECX = this
//
// (SetPrio, 0x005AFB80, is the mirror image: it passes the dword at -0x10 and its argument in the other order.)
// Callee-EAX rule (central audit 2026-11-23): the slot-34 target of the real class (0x005AFB10) writes EAX, but a subclass may override the slot with a function that returns without writing
// EAX (e.g. 0x005AEFC0), and then the original returns the EAX it had AT THE CALL = pRef (`mov eax,[esp+4]` loads the first argument and is never overwritten). So the call goes through a
// naked preload thunk (CallVf34Eax: ECX = this, EAX = pRef, EDX = the vtable, three stack arguments, `call [edx+0x88]`) and the lab mock is a naked EAX pass-through.
// (The original loads the vtable pointer before the element read; nothing is written between the two, so the order is not observable.)
// Convention: ECX = this, two stack arguments, RET 8 (vtable-only, no direct caller). Verified in the function lab (tests/lab/LINKSORTTIMEPRIOREFTAB_SetTime.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// __stdcall(self, eaxIn, a, b, c): ECX = self, EAX = eaxIn, EDX = [self]; pushes c, b, a and calls vtable slot 34 (0x88); returns the callee's EAX untouched.
__declspec(naked) uint32_t __stdcall LINKSORTTIMEPRIOREFTAB_SetTime_CallVf34Eax(void* /*self*/, uint32_t /*eaxIn*/, uint32_t /*a*/, uint32_t /*b*/, uint32_t /*c*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [esp + 8]
        mov  edx, dword ptr [ecx]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        call dword ptr [edx + 0x88]
        ret  20
    }
}
} // namespace

uint32_t __fastcall LINKSORTTIMEPRIOREFTAB_SetTime(void* self, void* /*edx*/, uint32_t pRef, uint32_t time) {
    const uint32_t eleSize = h2::rd<uint32_t>(self, 0x18);
    const uint32_t p = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(pRef + eleSize * 4u - 0xCu)), 0);
    return LINKSORTTIMEPRIOREFTAB_SetTime_CallVf34Eax(self, pRef, pRef, time, p);
}

} // namespace h2::impl
