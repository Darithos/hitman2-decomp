// FUN_0057cce0 -- 0x0057CCE0 -- vtable slot 1 of the Engine_If class (stored vtable 0x0065D8D0): shut the interface down: clear its method table, delete the singleton object kept in the global, null the global.
//
//   uint32_t __thiscall FUN_0057cce0(void* this, uint32_t unused);       // RET 4 (the one pushed argument is never read); ECX is not read on entry
//
//   r = FUN_0057cee0();                    // 0x0057CEE0: zero the 50-entry method table 0x006B5BB0 and the counter 0x006B5C78; __cdecl-like, no argument, ignores ECX; EAX = 0 (xor eax,eax)
//   obj = [0x006B5C7C];                    // the singleton (a global POINTER, may be null)
//   if (obj) r = obj.vf0(1);               // `mov eax,[ecx] ; push 1 ; call [eax]`: slot 0 = the scalar deleting destructor, one stack argument, RET 4 (receiver class unknown)
//   [0x006B5C7C] = 0;
//   return r;                              // EAX = the destructor's result, or the 0x0057CEE0 result when the global was null (nothing writes EAX afterwards)
//
// EAX (callee-EAX rule): the virtual call goes through a naked thunk that enters the callee with the original's EAX (= the vtable pointer) and ECX = obj; a slot-0 target may return without
// writing EAX. The lab mocks sometimes return their entry EAX unchanged to prove the thunk. The only direct caller is the vtable 0x0065D8D4 (slot 1).
// Globals: 0x006B5C7C (read, written 0). Verified in the function lab (tests/lab/FUN_0057cce0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,[ecx] ; push 1 ; call [eax]   (EAX = the vtable pointer at the call; the callee pops its argument)
__declspec(naked) uint32_t __stdcall FUN_0057cce0_CallDtor(void* /*obj*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [ecx]
        push 1
        call dword ptr [eax]
        ret  4
    }
}
} // namespace

uint32_t __fastcall FUN_0057cce0(void* /*ecx*/, void* /*edx*/, uint32_t /*unused*/) {
    uint32_t eax = h2::callCdecl<uint32_t>(0x0057CEE0);
    void* const obj = h2::gp(0x006B5C7C);
    if (obj) eax = FUN_0057cce0_CallDtor(obj);
    h2::gset<uint32_t>(0x006B5C7C, 0u);
    return eax;
}

} // namespace h2::impl
