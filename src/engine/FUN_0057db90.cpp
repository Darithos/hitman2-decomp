// FUN_0057db90 -- 0x0057DB90 -- vtable slot 1 of the Item_If class (stored vtable 0x0065D918): shut the interface down: clear its method table, delete the singleton object kept in the global, null the global.
//
//   uint32_t __thiscall FUN_0057db90(void* this, uint32_t unused);       // RET 4 (the one pushed argument is never read); ECX is not read on entry
//
//   r = FUN_0057dd90(ECX = [0x006B5D4C]);  // 0x0057DD90: zero the 50-entry method table 0x006B5C80 and the counter 0x006B5D48; no argument, ignores ECX (the original still loads it from the global first); EAX = 0
//   obj = [0x006B5D4C];                    // re-read after the call: the singleton (a global POINTER, may be null)
//   if (obj) r = obj.vf0(1);               // `mov eax,[ecx] ; push 1 ; call [eax]`: slot 0 = the scalar deleting destructor, one stack argument, RET 4 (receiver class unknown)
//   [0x006B5D4C] = 0;
//   return r;                              // EAX = the destructor's result, or the 0x0057DD90 result when the global was null (nothing writes EAX afterwards)
//
// The first global read only feeds ECX of the table-clear call (the callee overwrites it), but it is a real read and ECX is part of the call log, so it is kept. EAX (callee-EAX rule): the virtual call
// goes through a naked thunk that enters the callee with the original's EAX (= the vtable pointer); the lab mocks sometimes return their entry EAX unchanged. The only direct caller is the vtable 0x0065D91C (slot 1).
// Globals: 0x006B5D4C (read twice, written 0). Verified in the function lab (tests/lab/FUN_0057db90.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,[ecx] ; push 1 ; call [eax]   (EAX = the vtable pointer at the call; the callee pops its argument)
__declspec(naked) uint32_t __stdcall FUN_0057db90_CallDtor(void* /*obj*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [ecx]
        push 1
        call dword ptr [eax]
        ret  4
    }
}
} // namespace

uint32_t __fastcall FUN_0057db90(void* /*ecx*/, void* /*edx*/, uint32_t /*unused*/) {
    uint32_t eax = h2::callThis<uint32_t>(0x0057DD90, h2::gp(0x006B5D4C));
    void* const obj = h2::gp(0x006B5D4C);
    if (obj) eax = FUN_0057db90_CallDtor(obj);
    h2::gset<uint32_t>(0x006B5D4C, 0u);
    return eax;
}

} // namespace h2::impl
