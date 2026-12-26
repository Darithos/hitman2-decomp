// STRREFTAB_RemoveStr -- 0x005AFE20 -- reftab.cpp: walk the table's iterator, compare each item with a string and remove the first match.
//
//   uint32_t __thiscall STRREFTAB_RemoveStr(STRREFTAB* this, const char* a1);      // RET 4; EAX = see below
//
// if (this == 0) return (EAX unchanged on entry);                  // `entryEax` second parameter
// it[3] (the original's sub esp,0xc: 12 bytes, the callee writes all of it);
// this.vf18(it);                                                   // slot 0x48
// eax = this.vf20(it);                                             // slot 0x50: next item (full EAX through a preload thunk, EAX at the call = &it)
// if (it[0] == 0) return eax;
// loop: if (cmp(eax, a1) /* 0x00619070, cdecl, 2 args, plain RET */ == 0) return this.vf17(it);     // slot 0x44 = 0x005AE3B0 RET 4 (remove at the iterator), EAX = its result
//                                                                                                     //   (original's EAX at the call = &it, preload thunk)
//       eax = this.vf20(it);  /* EAX at the call = &it */  if (it[0] != 0) continue;  return eax;
// Slots (vtable the base class stores 0x0063B438, derived 0x0063B530; both agree): 17 = 0x005AE3B0 RET 4, 20 = 0x005AE2D0 RET 4. Receiver family STRREFTAB: rule (m) not applied.
// pad 0x005AFE4F(1 byte `nop`, skipped).
// Verified in the function lab (tests/lab/STRREFTAB_RemoveStr.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ecx = self ; edx = vtable + slot*4 ; eax = eaxIn ; push arg ; call [edx]    (callee: __thiscall, one stack argument, RET 4)
__declspec(naked) uint32_t __cdecl RemoveStr_VCall1Eax(void* self, uint32_t slot, uint32_t arg, uint32_t eaxIn) {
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

uint32_t __fastcall STRREFTAB_RemoveStr(void* self, uint32_t entryEax, uint32_t a1) {
    if (self == nullptr) return entryEax;
    volatile uint32_t it[3];                                           // sub esp,0xc (written by the slots through the pointer)
    const uint32_t itp = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(it));
    h2::vcall<uint32_t>(self, 18, itp);                                // slot 0x48
    uint32_t eax = RemoveStr_VCall1Eax(self, 20, itp, itp);            // slot 0x50, EAX at the call = &it
    if (it[0] == 0) return eax;
    for (;;) {
        if (h2::callCdecl<uint32_t>(0x00619070, eax, a1) == 0u)
            return RemoveStr_VCall1Eax(self, 17, itp, itp);            // slot 0x44, EAX at the call = &it
        eax = RemoveStr_VCall1Eax(self, 20, itp, itp);                 // slot 0x50, EAX at the call = &it
        if (it[0] == 0) return eax;
    }
}

} // namespace h2::impl
