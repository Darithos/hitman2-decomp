// FUN_005b5460 -- 0x005B5460 -- iozip.cpp (module guess): slot 0 of the vtable 0x0065F418 (stored by the constructor at 0x005B6174 / 0x005B62F0): when the flag byte at
// this+8 is set, call slot 3 (+0xC) of the object at the unaligned dword this+0x15 with the unaligned dword at this+0x11 and return its result.
//
//   uint32_t __thiscall FUN_005b5460(void* this);                      // plain RET, no stack argument
//
//   al = this[8] ;  if (al == 0) return (entry EAX & 0xFFFFFF00) ;     // only AL written (`mov al,[ecx+8]`): entryEax
//   return (*(Obj**)(this+0x15))->vf3(*(uint32_t*)(this+0x11)) ;
// Convention from the bytes: ECX read first, no stack argument read, plain RET = __thiscall without arguments (vtable slot only, no direct caller).
// Slot 3 of the object at +0x15: receiver class unknown. Its pop count from the original's frame: one push and the plain `ret` right after the call, which returns to the
// caller only if the slot pops exactly 4.
// EAX: flag clear -> the CALLER's EAX with AL = 0 (`entryEax`); flag set -> the slot's EAX. Callee-EAX rule: the original enters the slot with EAX = the object pointer
// (EDX = its vtable); the call goes through the naked preload thunk FUN_005b5460_CallEax, which enters it with the same ECX / EAX / EDX and stack argument.
// Verified in the function lab (tests/lab/FUN_005b5460.cpp; EaxThunk). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// EAX = ECX = obj, EDX = [obj] ; push arg ; call [EDX+0xC] (slot 3, pops 4)
__declspec(naked) uint32_t __stdcall FUN_005b5460_CallEax(void* /*obj*/, uint32_t /*arg*/) {
    __asm {
        mov  eax, dword ptr [esp + 4]
        mov  edx, dword ptr [eax]
        push dword ptr [esp + 8]
        mov  ecx, eax
        call dword ptr [edx + 0Ch]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_005b5460(void* self, uint32_t entryEax) {
    const uint8_t al = h2::rd<uint8_t>(self, 8);
    if (al == 0u) return entryEax & 0xFFFFFF00u;
    void* const o = h2::rdp(self, 0x15);
    const uint32_t arg = h2::rd<uint32_t>(self, 0x11);
    return FUN_005b5460_CallEax(o, arg);
}

} // namespace h2::impl
