// ZWINOBJSPRITEHOLDER vtable slot 2 -- 0x005ADF40 -- `find(a1)` or else `add(a1)`: slot 11 first; a non-null result is returned advanced by 4, a null result falls through to slot 1.
//
//   uint32_t __thiscall ZWINOBJSPRITEHOLDER_vf002(ZWINOBJSPRITEHOLDER* this, uint32_t a1);    // RET 4
//
//   r = this->slot11(a1);                            // `mov eax,[esi]; push edi; call [eax+0x2C]`: __thiscall RET 4, ECX = this, EAX = the vtable pointer at the call
//   if (r != 0) return r + 4;                        // `add eax,4` (32-bit wrap-around); EAX = r + 4
//   return this->slot1(a1);                          // `mov edx,[esi]` (vtable RE-READ after the first call); `push edi; mov ecx,esi; call [edx+4]`; EAX = the slot-1 target's EAX
//
// EAX AT THE RET: the first call's result + 4, or the second call's EAX. At the second call the original's EAX is 0 (the `test eax,eax; jz` that led there), so a slot-1 target that
// returns without writing EAX hands back 0; the first call is entered with EAX = the vtable pointer. Both targets in the known vtables are not leaky (slot 11: 0x005AE130 in
// vtables 0x0063B438/0x0063B530, RET 4; slot 1: 0x005ADEC0, RET 4: tools/audit_callee_eax.py, data/vtables_raw.json), but the calls go through a helper that loads ECX/EAX/EDX like
// the original, so a leaky override would behave the same. ARITY 4 for both slots in every vtable that holds this method (ZWINOBJSPRITEHOLDER 0x0063B438 and the sibling container
// class 0x0063B530 share it). ESI/EDI of the original only hold `this` and a1 across the calls (callee-saved).
// UNCHECKED BY THE LAB: the real slot-11 / slot-1 targets (mocked as naked RET 4 pass-throughs) and any receiver class outside the two known vtables.
// Verified in the function lab (tests/lab/ZWINOBJSPRITEHOLDER_vf002.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ecx = ecxv ; eax = eaxIn ; edx = edxv ; push a ; call fn   -- an original __thiscall callee with ONE stack argument (it pops it: RET 4).
__declspec(naked) uint32_t __stdcall ZWINOBJSPRITEHOLDER_vf002_CallThis1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t edxv, uint32_t a) {
    __asm {
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        mov  edx, [esp + 16]
        push dword ptr [esp + 20]
        call dword ptr [esp + 8]
        ret  20
    }
}
inline uint32_t P(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline uint32_t Slot(uint32_t vt, unsigned slot) { return h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 4u * slot); }
} // namespace

uint32_t __fastcall ZWINOBJSPRITEHOLDER_vf002(void* self, void* edx, uint32_t a1) {
    uint32_t vt = h2::rd<uint32_t>(self, 0);
    const uint32_t r = ZWINOBJSPRITEHOLDER_vf002_CallThis1(Slot(vt, 11), P(self), vt, P(edx), a1);
    if (r != 0u) return r + 4u;
    vt = h2::rd<uint32_t>(self, 0);
    return ZWINOBJSPRITEHOLDER_vf002_CallThis1(Slot(vt, 1), P(self), 0u, vt, a1);
}

} // namespace h2::impl
