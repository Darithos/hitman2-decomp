// FUN_005ecfa0 -- 0x005ECFA0 -- vtable method (slot 33 of the sound classes with vtables 0x00661730 ...; no direct caller): call this.vf34(arr[i]) for i = 0 .. count-1.
//
//   uint32_t __thiscall FUN_005ecfa0(void* this, const uint32_t* arr, int32_t count);   // RET 8; EAX = the last vf34 result, or the CALLER's EAX when count <= 0 (`entryEax`)
//
//   for (i = 0; i < count; ++i)                         // signed; `test ebx,ebx ; jle` skips the loop (EAX is never written on that path: the caller's EAX comes back)
//       r = this.vf34(arr[i]);                          // `mov ecx,[ebp+esi*4] ; mov eax,[edi] ; push ecx ; mov ecx,edi ; call [eax+0x88]`: __thiscall, ONE stack argument, `RET 4`
//                                                       // (every known slot-34 target is 0x0047E340 = `ret 4`, which never writes EAX); the vtable is re-read for every call
//   return r;                                           // EAX after the loop = the last call's EAX; arr[i] is read from memory in every iteration (the callee may change it)
//
// Callee-EAX (R1/stricter wave rule): EAX at the call is the vtable pointer ([this], loaded into EAX right before the push), so the call goes through a naked thunk that enters the
// callee with ECX = this, EAX = [this]; the real slot-34 target 0x0047E340 is `ret 4` and returns that vtable pointer in EAX; the lab mock is a naked pass-through with RET 4.
// The second parameter is `entryEax` (the hook stub copies the caller's EAX into EDX): the original is entered through lab::EaxThunk in the test.
// Callers: vtable slots only (0x006617B4 ...). Convention from the asm (ECX = this, two stack arguments, `RET 8`).
// Verified in the function lab (tests/lab/FUN_005ecfa0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// ecx = obj ; eax = [obj] ; push a ; call [eax+0x88]        (the callee pops the one argument)
__declspec(naked) uint32_t __stdcall FUN_005ecfa0_Call34(void* /*obj*/, uint32_t /*a*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push dword ptr [esp + 8]
        call dword ptr [eax + 0x88]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_005ecfa0(void* self, uint32_t entryEax, const uint32_t* arr, int32_t count) {
    uint32_t r = entryEax;
    for (int32_t i = 0; i < count; ++i) r = FUN_005ecfa0_Call34(self, arr[i]);
    return r;
}

} // namespace h2::impl
