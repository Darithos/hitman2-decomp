// FUN_005b3e80 -- 0x005B3E80 -- look up through the sub-object at this+4 (virtual slot 27 = +0x6C, one argument) and return the result + 4, or 0 when the lookup finds nothing.
//
//   uint32_t __thiscall FUN_005b3e80(void* this, uint32_t key);      // RET 4; vtable slot 8 of the class block at 0x0065F3A4 (no direct caller)
//
//   o = [this+4];
//   r = o->vf27(key);                                   // `mov eax,[ecx] ; push edx ; call [eax+0x6C]`: ECX = o, EAX = o's vtable, EDX = key; the slot takes one stack argument (RET 4)
//   return r ? r + 4 : 0;                               // `test eax,eax ; jnz` -> `add eax,4` / else EAX stays 0
//
// EAX AT THE RET (CALLEE-EAX): the slot's result is tested and returned (+4) in full. The receiver is a LOADED pointer (any class), so a target may leave EAX alone: then the original's
// EAX at the call is the vtable pointer. The call therefore goes through a naked thunk that loads ECX, EAX (= the vtable), EDX (= key) like the original (ZWINOBJSPRITEHOLDER_vf025's
// CallThis1 helper). The arity of slot 27 (one stack argument) comes from the `push edx` with no `add esp` after the call and the function's own `ret 4`.
// Verified in the function lab (tests/lab/FUN_005b3e80.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ecx = ecxv ; eax = eaxIn ; edx = edxv ; push a ; call fn   -- a __thiscall callee with ONE stack argument (it pops it: RET 4), entered like the original's virtual call.
__declspec(naked) uint32_t __stdcall FUN_005b3e80_CallThis1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t edxv, uint32_t a) {
    __asm {
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        mov  edx, [esp + 16]
        push dword ptr [esp + 20]
        call dword ptr [esp + 8]
        ret  20
    }
}
} // namespace

uint32_t __fastcall FUN_005b3e80(void* self, void* /*edx*/, uint32_t key) {
    const void* const o = h2::rdp(self, 4);
    const uint32_t vt = h2::rd<uint32_t>(o, 0);
    const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0x6C);
    const uint32_t r = FUN_005b3e80_CallThis1(fn, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(o)), vt, key, key);
    return r != 0u ? r + 4u : 0u;
}

} // namespace h2::impl
