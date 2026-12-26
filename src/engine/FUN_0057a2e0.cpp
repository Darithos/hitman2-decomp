// FUN_0057a2e0 -- 0x0057A2E0 -- scriptfactory.cpp: shut the script-factory singleton down: clear the method table, delete the object held in the global 0x006B5BA4 (virtual scalar
// deleting destructor, slot 0, flag 1) and null the global.
//
//   uint32_t __stdcall-shaped FUN_0057a2e0(<ECX/EDX not read>, uint32_t a1);      // RET 4; a1 is never read (data reference only: 0x0065D884, a vtable slot; no direct caller)
//
//   [0x006B5BA4]                                       // dead read (`mov ecx,[g]` before the call: ECX is overwritten by the callee; the access is kept)
//   r = 0x0057A500();                                  // clears the table + counter, no stack argument, plain RET, writes ALL of EAX (xor eax,eax); ECX not read
//   obj = [0x006B5BA4];                                // re-read after the call
//   if (obj) r = obj->vf0(1);                          // `mov eax,[ecx] ; push 1 ; call [eax]`: slot 0 (the scalar deleting destructor), one stack argument popped by the callee; EAX at the call =
//                                                      //   the vtable pointer (naked preload thunk: the callee's EAX, even if it leaves EAX untouched, is the result)
//   [0x006B5BA4] = 0;
//   return r;                                          // the virtual call's EAX, or 0x0057A500's EAX when the global was null
//
// Globals: 0x006B5BA4 (pointer; read twice, written). Callee-EAX (R1): 0x0057A500 writes all of EAX (xor eax,eax); the virtual destructor goes through the preload thunk.
// Verified in the function lab (tests/lab/FUN_0057a2e0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,vt ; push 1 ; call [eax]    (the original's register state at the call: ECX = obj, EAX = the vtable pointer, slot 0, one stack argument)
__declspec(naked) uint32_t __stdcall FUN_0057a2e0_CallDtor(void* /*obj*/, uint32_t /*vt*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [esp + 8]
        push 1
        call dword ptr [eax]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_0057a2e0(void* /*ecx*/, void* /*edx*/, uint32_t /*a1*/) {
    (void)h2::g<uint32_t>(0x006B5BA4);
    uint32_t r = h2::callCdecl<uint32_t>(0x0057A500);
    void* const obj = h2::gp(0x006B5BA4);
    if (obj) {
        const uint32_t vt = h2::rd<uint32_t>(obj, 0);
        r = FUN_0057a2e0_CallDtor(obj, vt);
    }
    h2::gset<uint32_t>(0x006B5BA4, 0u);
    return r;
}

} // namespace h2::impl
