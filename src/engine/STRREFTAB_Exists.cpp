// STRREFTAB_Exists -- 0x005AFF70 -- reftab.cpp: does the table's iterator yield an item equal to the string a1?
//
//   bool __thiscall STRREFTAB_Exists(STRREFTAB* this, const char* a1);          // RET 4; AL = 0/1 ONLY, EAX bits 8..31 = see below
//
// if (this == 0) return (entryEax & 0xFFFFFF00);                  // `entryEax` second parameter; `xor al,al` only writes AL
// it[3] (the original's sub esp,0xc: 12 bytes, the callee writes all of it);
// this.vf18(it);  eax = this.vf20(it);                              // slots 0x48 / 0x50 (slot 20 through a preload thunk, EAX at every call = &it)
// while (it[0] != 0) { if (cmp(eax, a1) /* 0x00619070 cdecl, 2 args */ == 0) return 1;  /* `mov al,1` with EAX == 0 (the compare result) */  eax = this.vf20(it); }
// return (eax & 0xFFFFFF00);                                        // AL = 0; EAX = the last slot-20 result
// Slots (vtable the base class stores 0x0063B438, derived 0x0063B530; both agree): 18 = 0x005AE270 RET 4, 20 = 0x005AE2D0 RET 4. Receiver family STRREFTAB: rule (m) not applied.
// pad 0x005AFF9F(1 byte `nop`, skipped).
// Verified in the function lab (tests/lab/STRREFTAB_Exists.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ecx = self ; edx = vtable + slot*4 ; eax = eaxIn ; push arg ; call [edx]    (callee: __thiscall, one stack argument, RET 4)
__declspec(naked) uint32_t __cdecl Exists_VCall1Eax(void* self, uint32_t slot, uint32_t arg, uint32_t eaxIn) {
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
} // namespace

uint32_t __fastcall STRREFTAB_Exists(void* self, uint32_t entryEax, uint32_t a1) {
    if (self == nullptr) return entryEax & 0xFFFFFF00u;
    volatile uint32_t it[3];                                           // sub esp,0xc (written by the slots through the pointer)
    const uint32_t itp = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(it));
    h2::vcall<uint32_t>(self, 18, itp);                                // slot 0x48
    uint32_t eax = Exists_VCall1Eax(self, 20, itp, itp);               // slot 0x50, EAX at the call = &it
    while (it[0] != 0) {
        if (h2::callCdecl<uint32_t>(0x00619070, eax, a1) == 0u) return 1u;
        eax = Exists_VCall1Eax(self, 20, itp, itp);                    // slot 0x50, EAX at the call = &it
    }
    return eax & 0xFFFFFF00u;
}

} // namespace h2::impl
