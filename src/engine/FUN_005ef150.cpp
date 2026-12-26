// FUN_005ef150 -- 0x005EF150 -- sound-engine object vtable slot 30 (vtables 0x00661420 / 0x00661810; no direct caller): `return this->vf113(this->vf21(a))`.
//
//   uint32_t __thiscall FUN_005ef150(void* this, uint32_t a);        // RET 4; EAX = the result of vf113 (all of EAX, it is the LAST call)
//
//   vt = [this];                                    // `mov edi,[esi]` : read ONCE, both slots come from this table
//   r  = vt[0x54/4 = 21](this, a);                  // `push eax(=a) ; call [edi+0x54]`  __thiscall, ECX = this, EAX = a at the call, one stack argument (slot 21 = 0x005EF0E0, RET 4)
//   return vt[0x1C4/4 = 113](this, r);              // `push eax(=r) ; mov ecx,esi ; call [edi+0x1c4]`  EAX = r at the call (slot 113 = 0x005EF120, RET 4)
//
// Callee-EAX (stricter wave rule): both calls are virtual through `this`, so each goes through a naked preload thunk that enters the slot with the EAX the original has there (a for the
// first call, the first result for the second) and ECX = this; the lab mocks are naked pass-throughs that sometimes return their entry EAX. The first result is passed on in full
// (a slot that left EAX alone would hand `a` on, as in the original). Both slot targets in the two known vtables (0x005EF0E0, 0x005EF120) are non-leaky RET 4 functions.
// Convention decided from the asm (ECX read, RET 4, `mov esi,ecx`); the only references are the two vtable slots (0x00661498, 0x00661888): no direct caller.
// Verified in the function lab (tests/lab/FUN_005ef150.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// ecx = ecxv ; eax = eaxIn ; push arg ; call fn   (fn = an original __thiscall slot target with one stack argument: RET 4)
__declspec(naked) uint32_t __stdcall FUN_005ef150_Call1(uint32_t /*ecxv*/, uint32_t /*eaxIn*/, uint32_t /*fn*/, uint32_t /*arg*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [esp + 12]
        push dword ptr [esp + 16]
        call edx
        ret  16
    }
}
inline uint32_t P(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall FUN_005ef150(void* self, void* /*edx*/, uint32_t a) {
    const void* const vt = h2::rdp(self, 0);
    const uint32_t r = FUN_005ef150_Call1(P(self), a, h2::rd<uint32_t>(vt, 0x54), a);
    return FUN_005ef150_Call1(P(self), r, h2::rd<uint32_t>(vt, 0x1C4), r);
}

} // namespace h2::impl
