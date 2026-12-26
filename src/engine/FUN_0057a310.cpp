// FUN_0057a310 -- 0x0057A310 -- scriptfactory.cpp: like 0x0057A2E0 but only when the singleton exists: clear the method table, delete the object held in the global 0x006B5BA4
// (virtual scalar deleting destructor, slot 0, flag 1) and null the global.
//
//   uint32_t __thiscall-shaped FUN_0057a310(<ECX not read>);      // plain RET, no stack argument (callers 0x00579725 (via the thunk 0x00579710) and 0x0057A235)
//
//   obj = [0x006B5BA4];
//   if (obj) {
//       r = 0x0057A500();                              // clears the table + counter; plain RET, no stack argument, writes ALL of EAX; ECX not read
//       obj = [0x006B5BA4];                            // re-read after the call
//       if (obj) r = obj->vf0(1);                      // `mov eax,[ecx] ; push 1 ; call [eax]`: slot 0 (scalar deleting destructor), one stack argument popped by the callee, EAX at the
//                                                      //   call = the vtable pointer (naked preload thunk)
//   }
//   [0x006B5BA4] = 0;
//   return r;
//
// EAX (R1): when the global is null at entry NOTHING writes EAX (the function returns the CALLER's EAX unchanged): second parameter `entryEax` (the hook stub copies the caller's EAX into
// EDX); otherwise EAX = 0x0057A500's result (second test null) or the virtual call's.
// Globals: 0x006B5BA4 (pointer; read twice, written). Verified in the function lab (tests/lab/FUN_0057a310.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,vt ; push 1 ; call [eax]    (the original's register state at the call: ECX = obj, EAX = the vtable pointer, slot 0, one stack argument)
__declspec(naked) uint32_t __stdcall FUN_0057a310_CallDtor(void* /*obj*/, uint32_t /*vt*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [esp + 8]
        push 1
        call dword ptr [eax]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_0057a310(void* /*ecx*/, uint32_t entryEax) {
    uint32_t r = entryEax;
    void* obj = h2::gp(0x006B5BA4);
    if (obj) {
        r = h2::callCdecl<uint32_t>(0x0057A500);
        obj = h2::gp(0x006B5BA4);
        if (obj) {
            const uint32_t vt = h2::rd<uint32_t>(obj, 0);
            r = FUN_0057a310_CallDtor(obj, vt);
        }
    }
    h2::gset<uint32_t>(0x006B5BA4, 0u);
    return r;
}

} // namespace h2::impl
