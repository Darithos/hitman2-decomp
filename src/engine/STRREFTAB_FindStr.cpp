// STRREFTAB_FindStr -- 0x005AFE90 -- reftab.cpp: return the first node of the table's iterator whose string (first dword of the node) equals a1, or 0.
//
//   void* __thiscall STRREFTAB_FindStr(STRREFTAB* this, const char* a1);       // RET 4; EAX = the node pointer or 0 (all of EAX: `xor eax,eax` / `mov eax,edi`)
//
// if (this == 0) return 0;
// it[3] (the original's sub esp,0xc: 12 bytes, the callee writes all of it);
// this.vf18(it);                                                   // slot 0x48
// node = this.vf21(it);                                            // slot 0x54 (result in EDI; called through a preload thunk, EAX at every call = &it, so a slot that left EAX alone would hand it back)
// while (node != 0) { if (cmp(*(uint32_t*)node, a1) /* 0x00619070 cdecl, 2 args */ == 0) return node;  node = this.vf21(it); }
// return 0;
// Slots (vtable the base class stores 0x0063B438, derived 0x0063B530; both agree): 18 = 0x005AE270 RET 4, 21 = 0x005AE2F0 RET 4. Receiver family STRREFTAB: rule (m) not applied.
// pad 0x005AFEBE(2 bytes `mov edi,edi`, skipped).
// Verified in the function lab (tests/lab/STRREFTAB_FindStr.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ecx = self ; edx = vtable + slot*4 ; eax = eaxIn ; push arg ; call [edx]    (callee: __thiscall, one stack argument, RET 4)
__declspec(naked) uint32_t __cdecl FindStr_VCall1Eax(void* self, uint32_t slot, uint32_t arg, uint32_t eaxIn) {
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

uint32_t __fastcall STRREFTAB_FindStr(void* self, void* /*edx*/, uint32_t a1) {
    if (self == nullptr) return 0u;
    volatile uint32_t it[3];                                           // sub esp,0xc (written by the slots through the pointer)
    const uint32_t itp = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(it));
    h2::vcall<uint32_t>(self, 18, itp);                                // slot 0x48
    uint32_t node = FindStr_VCall1Eax(self, 21, itp, itp);             // slot 0x54, EAX at the call = &it
    while (node != 0u) {
        const uint32_t str = h2::rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(node)), 0);
        if (h2::callCdecl<uint32_t>(0x00619070, str, a1) == 0u) return node;
        node = FindStr_VCall1Eax(self, 21, itp, itp);                  // slot 0x54, EAX at the call = &it
    }
    return 0u;
}

} // namespace h2::impl
