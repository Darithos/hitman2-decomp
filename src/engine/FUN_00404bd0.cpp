// FUN_00404bd0 -- 0x00404BD0 -- configreader.cpp (module guess): slot 6 of the vtables 0x0063B5B0 (stored at 0x004037D8) and 0x0063B630 (stored at 0x004059CD): hand
// this+0x84 to slot 0 of the object at g_pSysInterface+0x1704 and return its result.
//
//   uint32_t __thiscall FUN_00404bd0(void* this);                      // plain RET, no stack argument
//
//   Obj* o = *(Obj**)([0x006A8C64] + 0x1704) ;  return o->vf0(this + 0x84) ;
// Convention from the bytes: ECX read (`add ecx,0x84`) before it is written, no stack argument read, plain RET = __thiscall without arguments (vtable slot only, no direct caller).
// Global: 0x006A8C64 (g_pSysInterface) read once, a pointer; the object at +0x1704 is read unchecked (the original never tests it).
// Slot 0 of that object: receiver class unknown (an object pointer loaded from the system interface). Its pop count from the original's frame: one push and the plain `ret`
// right after the call, which returns to the caller only if the slot pops exactly 4.
// EAX AT THE RET = the slot's EAX. Callee-EAX rule: the original enters the slot with EAX = the object pointer (and EDX = its vtable); the call goes through the naked preload
// thunk FUN_00404bd0_CallEax, which enters it with the same ECX / EAX / EDX and the same stack argument.
// Verified in the function lab (tests/lab/FUN_00404bd0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// EAX = ECX = obj, EDX = [obj] ; push arg ; call [EDX] (slot 0, pops 4)
__declspec(naked) uint32_t __stdcall FUN_00404bd0_CallEax(void* /*obj*/, void* /*arg*/) {
    __asm {
        mov  eax, dword ptr [esp + 4]
        mov  edx, dword ptr [eax]
        push dword ptr [esp + 8]
        mov  ecx, eax
        call dword ptr [edx]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_00404bd0(void* self, void* /*edx*/) {
    void* const o = h2::rdp(h2::gp(0x006A8C64), 0x1704);
    return FUN_00404bd0_CallEax(o, static_cast<uint8_t*>(self) + 0x84);
}

} // namespace h2::impl
