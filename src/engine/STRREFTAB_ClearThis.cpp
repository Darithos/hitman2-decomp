// STRREFTAB_ClearThis -- 0x005AFD20 -- reftab.cpp: release every item the table's iterator yields (a "clear" walk over this).
//
//   uint32_t __thiscall STRREFTAB_ClearThis(STRREFTAB* this);      // plain RET, no stack arguments, cdecl-free thiscall; callers pass `this` in ECX
//
// if (this == 0) return (EAX unchanged on entry);                  // never writes EAX on that path: second parameter `entryEax`
// it[3] (the original's sub esp,0xc: 12 bytes, the callee writes all of it);
// this.vf18(it);                                                   // slot 0x48: begin iteration, writes it[0..2]
// eax = this.vf20(it);                                             // slot 0x50: next item value (full EAX, the slot writes EAX on every path; called through a preload thunk
//                                                                  //   with the original's EAX = &it, so a slot that leaves EAX alone would hand it back)
// if (it[0] == 0) return eax;
// do { release(eax); eax = this.vf20(it);  /* original EAX at that call = the vtable pointer */ } while (it[0] != 0);
// return eax;                                                      // EAX = the result of the last vf20 call
// release(p): allocator = *(*(0x006643CC)) (the .rdata constant holds the ADDRESS 0x006A8C58; its value is read through it each time); if non-null alloc.vf3(p) (slot 3 = 0xC/4,
// one stack argument popped by the callee) else CRT free 0x005A0D12(p) (cdecl, `add esp,4`).
//
// Slots (vtable the base class stores: 0x0063B438 in 005AE5C0, derived 0x0063B530): 18 = 0x005AE270 RET 4, 20 = 0x005AE2D0 RET 4 (both vtables agree). Receiver class family
// STRREFTAB / ZWINOBJSPRITEHOLDER: rule (m) not applied (the pushes are all popped by their own calls).
// pad 0x005AFD4A(6 bytes, `lea ebx,[ebx]` loop alignment, skipped).
// Verified in the function lab (tests/lab/STRREFTAB_ClearThis.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ecx = self ; edx = vtable + slot*4 ; eax = eaxIn ; push arg ; call [edx]    (callee: __thiscall, one stack argument, RET 4)
__declspec(naked) uint32_t __cdecl ClearThis_VCall1Eax(void* self, uint32_t slot, uint32_t arg, uint32_t eaxIn) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [ecx]
        mov  eax, [esp + 8]
        lea  edx, [edx + eax * 4]
        push dword ptr [esp + 12]
        mov  eax, [esp + 20]
        call dword ptr [edx]
        ret
    }
}
void ClearThis_Release(uint32_t p) {
    void* const alloc = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::g<uint32_t>(h2::g<uint32_t>(0x006643CC))));
    if (alloc != nullptr) h2::vcall<uint32_t>(alloc, 3, p);
    else h2::callCdecl<uint32_t>(0x005A0D12, p);
}
} // namespace

uint32_t __fastcall STRREFTAB_ClearThis(void* self, uint32_t entryEax) {
    if (self == nullptr) return entryEax;
    volatile uint32_t it[3];                                           // sub esp,0xc (written by the slots through the pointer)
    const uint32_t itp = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(it));
    h2::vcall<uint32_t>(self, 18, itp);                                // slot 0x48 (result unused: EAX is rewritten by `lea eax,[esp+4]`)
    uint32_t eax = ClearThis_VCall1Eax(self, 20, itp, itp);            // slot 0x50, EAX at the call = &it
    if (it[0] == 0) return eax;
    do {
        ClearThis_Release(eax);
        eax = ClearThis_VCall1Eax(self, 20, itp, h2::rd<uint32_t>(self, 0));   // EAX at the call = [this] (vtable)
    } while (it[0] != 0);
    return eax;
}

} // namespace h2::impl
