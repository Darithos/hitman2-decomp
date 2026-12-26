// FUN_004cf320 -- 0x004CF320 -- doors.cpp: door/trigger predicate on an object `obj` (an actor/entity): does the object pass the test against the record this+0x4E?
//
//   uint32_t __thiscall FUN_004cf320(void* this, void* obj);                  // RET 4; EAX = 0, or (r & 0xFFFFFF00) | 1, or (r2 & 0xFFFFFF00) | (AL of r2 != 0)
//
//   if ([this+0x4E] == 0) return 0;                       // EAX = the loaded 0 (`mov eax,[esi+4E] ; test ; ... xor al,al`): all of EAX is 0
//   r = obj->vtable[115](0x002003E8);                     // call [vt+0x1CC], one stack argument, RET 4 (slot 115: every vtable of data/vtables_raw.json holds 0x0043E880, RET 4); EAX at the call = [obj]
//   if (AL(r) == 0) return (r & 0xFFFFFF00) | 1;          // `mov al,1`: bits 8..31 are the virtual call's
//   r2 = 0x004D0670(this, obj, [this+0x4E] (re-read), 0);  // __thiscall, RET 12 (three stack arguments: pushed 0, [this+4E], obj); EAX at the call = r
//   return (r2 & 0xFFFFFF00) | (AL(r2) != 0);             // `test al,al ; setnz al`
//
// Callee-EAX rule: both calls can return with EAX untouched on some path (a virtual slot, an SEH-framed 240-byte function), so each goes through a naked preload thunk (CF320_Call115 enters with
// EAX = the vtable pointer, CF320_Call enters with EAX = r) and the lab mocks are naked pass-throughs. The AL tests use the low byte only.
// Slot 115 is called on `obj` (not on this): the receiver's class is any; the pop count is read from the slot's only target 0x0043E880.
// Size 72. Verified in the function lab (tests/lab/FUN_004cf320.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,[ecx] ; push 0x002003E8 ; call [eax+0x1CC]          (RET 4 callee pops the argument)
__declspec(naked) uint32_t __stdcall CF320_Call115(void* /*obj*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [ecx]
        push 0x002003E8
        call dword ptr [eax + 0x1CC]
        ret  4
    }
}
// mov ecx,self ; mov eax,eaxv ; push 0 ; push a ; push obj ; call fn         (RET 12 callee pops the three arguments)
__declspec(naked) uint32_t __stdcall CF320_Call(uintptr_t /*fn*/, void* /*self*/, uint32_t /*eaxv*/, void* /*obj*/, uint32_t /*a*/) {
    __asm {
        mov  ecx, dword ptr [esp + 8]
        mov  eax, dword ptr [esp + 12]
        push 0
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        call dword ptr [esp + 16]
        ret  20
    }
}
} // namespace

uint32_t __fastcall FUN_004cf320(void* self, void* /*edx*/, void* obj) {
    if (h2::rd<uint32_t>(self, 0x4E) == 0u) return 0u;
    const uint32_t r = CF320_Call115(obj);
    if ((r & 0xFFu) == 0u) return (r & 0xFFFFFF00u) | 1u;
    const uint32_t a = h2::rd<uint32_t>(self, 0x4E);
    const uint32_t r2 = CF320_Call(h2::resolveCall(0x004D0670), self, r, obj, a);
    return (r2 & 0xFFFFFF00u) | (((r2 & 0xFFu) != 0u) ? 1u : 0u);
}

} // namespace h2::impl
