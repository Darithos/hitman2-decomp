// FUN_005d4b90 -- 0x005D4B90 -- vtable method (slot at 0x0066109C): forward its argument to slot 29 of the global object stored at 0x006A8C7C, with a second argument 0.
//
//   uint32_t __stdcall FUN_005d4b90(uint32_t a);                     // RET 4; ECX/EDX are not read (the first instruction writes EAX, then ECX is loaded from the global); EAX = the callee's EAX
//
//   p   = [0x0066441C]                    ; .rdata constant = 0x006A8C7C (the ADDRESS of a pointer global), read once
//   obj = [p]                             ; the global object (read unchecked)
//   return obj->vf29(a, 0);               ; `mov edx,[ecx]; push 0; push eax; call [edx+0x74]`, ECX = obj; the callee pops both arguments (the function's own `RET 4` right after the call
//                                         ; only balances if it does: the stack arguments are pushed by this function itself)
//
// Callee-EAX (R1, stricter wave rule): the receiver is a loaded pointer (any class), so the slot-29 target can return without writing EAX. EAX at the call is `a` (`mov eax,[esp+4]`
// stays in EAX through `push eax`), so the call goes through a naked preload thunk that enters the callee with ECX = obj, EAX = a, EDX = the vtable pointer, like the original.
// The lab mocks slot 29 with a naked pass-through that sometimes returns its entry EAX.
// Verified in the function lab (tests/lab/FUN_005d4b90.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,a ; mov edx,[ecx] ; push 0 ; push eax ; call [edx+0x74]   (the callee pops the 2 arguments)
__declspec(naked) uint32_t __stdcall F5D4B90_Call(void* /*obj*/, uint32_t /*a*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        push 0
        push eax
        call dword ptr [edx + 074h]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_005d4b90(void* /*ecx*/, void* /*edx*/, uint32_t a) {
    const uint32_t p = h2::g<uint32_t>(0x0066441C);          // .rdata: the address of the pointer global
    void* obj = h2::gp(p);                                    // the global object
    return F5D4B90_Call(obj, a);
}

} // namespace h2::impl
