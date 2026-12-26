// ZConditionList vtable slot 152 -- 0x0046BF00 -- pick a random index below the count of the sub-list at this+0x18 that differs from the argument, then forward it to the sub-list's slot 12.
//
//   uint32_t __thiscall ZConditionList_vf152(ZConditionList* this, int32_t a1);    // RET 4 (the tail target's RET 4); EAX = the slot-12 target's EAX
//
//   child = this[0x18];                                    // a ZWINOBJSPRITEHOLDER (the same sub-object as ZLIST_vf137)
//   n = child.vf5();                                       // `push edi; ... call [eax+0x14]`: the PUSH is only the callee-saved EDI (the target 0x005AE990 is RET 0, no argument), result = count
//   r = g_pSysInterface.vf72("Z:\code\engine\geomsextend\zconditionlist.cpp" /*0x00686994, address of a .data string*/, 399);    // [0x006A8C64] read AFTER vf5; slot 72 (0x00414D30) = rand(file,line), RET 8
//   x = r % n;                                             // `cdq; idiv edi` (SIGNED; n == 0 or INT_MIN / -1 would fault exactly like the original, never driven)
//   if (x == a1) x = static_cast<int32_t>(static_cast<uint32_t>(x) + 1u) % n;                          // `lea eax,[edx+1]; cdq; idiv edi`
//   return this[0x18].vf12(x);                             // [this+0x18] re-read AFTER the divisions: `mov ecx,[esi+0x18]; mov eax,[ecx]; ...; jmp [eax+0x30]` (tail jump, RET 4 target 0x005AE180)
//
// EAX at the tail jump is the sub-list's vtable pointer (`mov eax,[ecx]`), ECX = the sub-list, EDX = x: a target that returns without writing EAX hands the vtable pointer back (callee-EAX
// rule), so the tail is a naked thunk that preloads EAX, ECX and EDX like the original; the slot-5 call (result = divisor, EAX at the call = the vtable pointer) is a naked thunk too.
// R2: no locals passed by address. Global read: 0x006A8C64 (g_pSysInterface, POINTER); 0x00686994 is only passed by address (h2::gaddr).
// UNCHECKED by the lab: a count of 0 (division by zero faults in both) and the class of the sub-list (assumed ZWINOBJSPRITEHOLDER for the RET counts of slots 5 and 12).
// Verified in the function lab (tests/lab/ZConditionList_vf152.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov eax,[ecx] ; call [eax+0x14] ; ret      -- child.vf5(): RET 0 target, EAX preloaded with the vtable pointer
__declspec(naked) uint32_t __fastcall ZConditionList_vf152_CallSlot5(void* /*child*/) {
    __asm {
        mov  eax, [ecx]
        call dword ptr [eax + 0x14]
        ret
    }
}
// mov ecx,[ecx+0x18] ; mov eax,[ecx] ; mov edx,x ; push x ; call [eax+0x30] ; ret 4      -- the tail jump (target RET 4), EAX = vtable pointer of the sub-list
__declspec(naked) uint32_t __fastcall ZConditionList_vf152_Tail12(void* /*self*/, void* /*edx*/, uint32_t /*x*/) {
    __asm {
        mov  ecx, [ecx + 0x18]
        mov  eax, [ecx]
        mov  edx, [esp + 4]
        push edx
        call dword ptr [eax + 0x30]
        ret  4
    }
}
} // namespace

uint32_t __fastcall ZConditionList_vf152(void* self, void* /*edx*/, int32_t a1) {
    const int32_t n = static_cast<int32_t>(ZConditionList_vf152_CallSlot5(h2::rdp(self, 0x18)));
    const void* const sys = h2::gp(0x006A8C64);
    const int32_t r = static_cast<int32_t>(h2::vcall<uint32_t>(sys, 72, static_cast<const void*>(h2::gaddr(0x00686994)), 0x18Fu));
    int32_t x = r % n;
    if (x == a1) x = static_cast<int32_t>(static_cast<uint32_t>(x) + 1u) % n;
    return ZConditionList_vf152_Tail12(self, nullptr, static_cast<uint32_t>(x));
}

} // namespace h2::impl
