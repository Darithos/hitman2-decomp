// FUN_005d6030 -- 0x005D6030 -- SDL script engine forwarder (vtable data reference 0x00661014 only): translate a2 through the engine object's table (0x004206C0, via the .rdata cell 0x0066444C) and,
// when both the translated value and a1 are non-zero, call slot 0 of the sub-object embedded at [this+0xc]+8 with (a1, translated, a3).
//
//   uint32_t __thiscall FUN_005d6030(void* this, uint32_t a1, uint32_t a2, uint32_t a3);    // RET 0xC; vtable slot only, no direct caller
//
//   eng = [g_pSysInterface + 0x98] ;                                  // `mov ecx,[0x6643D8]` is the .rdata cell holding the ADDRESS 0x006A8C64 of g_pSysInterface; `mov edx,[ecx]` reads the global
//   r = [0x0066444C](eng, a2) ;                                       // `call dword ptr [0x0066444C]` (the cell holds 0x004206C0: __thiscall, one stack argument, RET 4, EAX = a table entry or 0)
//   if (r == 0) return r ;                                            // EAX = 0
//   if (a1 == 0) return r ;                                           // EAX = r
//   sub = [this+0xc] + 8 ;                                            // ECX; its vtable pointer is the dword AT sub ([P+8]), read BEFORE the three pushes
//   return sub->vf0(a1, r, a3) ;                                      // `call [esi]`: slot 0, three stack dwords pushed as (a3, r, a1) = C order (a1, r, a3); EAX = r and EDX = a1 at the call;
//                                                                     //   the target pops them (assumed RET 0xC: the pops are not provable from this function, no direct slot owner)
//
// Callee-EAX (stricter rule for a virtual call whose result reaches EAX): the call goes through a naked preload thunk that enters the slot with the original's registers (ECX = sub, EAX = r, EDX = a1,
// ESI = the vtable pointer as the original keeps it) and the three arguments; the result of the slot (which may leave EAX alone) is returned unchanged.
// Global read: 0x006A8C64 (g_pSysInterface, a pointer: declared in the lab test). The cells 0x006643D8 and 0x0066444C are .rdata: the call target is read from the second one at the call, like the original.
// Verified in the function lab (tests/lab/FUN_005d6030.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// stdcall(obj, eaxIn, a1, a3): ECX = obj, EAX = eaxIn, EDX = a1, ESI = [obj] (vtable pointer); pushes a3, eaxIn, a1; call [esi] (slot 0); EAX / ST0 = the slot's.
__declspec(naked) uint32_t __stdcall F6030_CallSlot0(void* /*obj*/, uint32_t /*eaxIn*/, uint32_t /*a1*/, uint32_t /*a3*/) {
    __asm {
        push esi
        mov  ecx, dword ptr [esp + 8]
        mov  esi, dword ptr [ecx]
        mov  eax, dword ptr [esp + 12]
        mov  edx, dword ptr [esp + 16]
        push dword ptr [esp + 20]
        push eax
        push edx
        call dword ptr [esi]
        pop  esi
        ret  16
    }
}
} // namespace

uint32_t __fastcall FUN_005d6030(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    void* sys = h2::gp(0x006A8C64);                                      // mov ecx,[0x6643D8] ; mov edx,[ecx]
    void* eng = h2::rdp(sys, 0x98);                                      // mov ecx,[edx+0x98]
    const uint32_t r = h2::callThis<uint32_t>(h2::g<uint32_t>(0x0066444C), eng, a2);   // call dword ptr [0x0066444C]
    if (r == 0u) return r;
    if (a1 == 0u) return r;
    void* sub = static_cast<uint8_t*>(h2::rdp(self, 0xC)) + 8;          // mov ecx,[esi+0xc] ; add ecx,8
    return F6030_CallSlot0(sub, r, a1, a3);
}

} // namespace h2::impl
