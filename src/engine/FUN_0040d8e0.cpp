// FUN_0040d8e0 -- 0x0040D8E0 -- destructor body: set the vtable to 0x0063B920, run FUN_0040e8f0 (empties the list held at this+4), then delete the object at this+8 (slot 0, argument 1).
//
//   uint32_t __thiscall FUN_0040d8e0(void* this);         // RET (no stack arguments); called from FUN_0040d8c0 and two SEH unwind funclets (0x0062A473, 0x0062A493: `jmp 0x0040D8E0`)
//
//   this->0x00 = 0x0063B920;
//   0x0040E8F0(this);                                      // __thiscall, no stack arguments (RET); result kept in EAX
//   obj = this->0x08;                                      // read AFTER the call (the callee may change it)
//   if (obj) obj->vf0(1);                                  // `mov eax,[ecx]; push 1; call [eax]`, ECX = obj, the callee pops its argument (RET 4)
//   return EAX;
//
// EAX AT THE RET (callee-EAX rule): obj == 0: EAX = the result of 0x0040E8F0; that function (138 bytes, plain RET) leaves EAX untouched on its early exits (this->0x04 == 0 and the like),
//   so it returns the EAX it was ENTERED with, which is this function's entry EAX (`push esi; mov esi,ecx; mov [esi],..` never touch EAX): `uint32_t entryEax` (the stub passes it in EDX) and the
//   call goes through the naked thunk CallThisEax0 (ECX = this, EAX = entryEax). obj != 0: EAX = the slot-0 callee's EAX with EAX = the vtable pointer preloaded (VCall0Del).
// Verified in the function lab (tests/lab/FUN_0040d8e0.cpp): 0x0040E8F0 is mocked by a naked pass-through (it returns its entry EAX half the time). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- for an original __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall FUN_0040d8e0_CallThisEax0(uintptr_t /*fn*/, void* /*ecxv*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
// mov ecx, obj ; mov eax, [ecx] ; push 1 ; call [eax]     (the original's sequence; returns the callee's EAX)
__declspec(naked) uint32_t __stdcall FUN_0040d8e0_VCall0Del(void* /*obj*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push 1
        call dword ptr [eax]
        ret  4
    }
}
} // namespace

uint32_t __fastcall FUN_0040d8e0(void* self, uint32_t entryEax) {
    h2::wr<uint32_t>(self, 0x00, 0x0063B920u);
    const uint32_t eax = FUN_0040d8e0_CallThisEax0(h2::resolveCall(0x0040E8F0), self, entryEax);
    void* const obj = h2::rdp(self, 0x08);
    if (!obj) return eax;
    return FUN_0040d8e0_VCall0Del(obj);
}

} // namespace h2::impl
