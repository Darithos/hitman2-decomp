// RemoveCUIAction -- 0x0050A5F0 -- tracklnk_hm2.cpp: send the "remove CUI action" message to this track-link object. Called from DisablePickupClothes (0x0050B21F), DisableDrag (0x0050C05F),
// EndDrag (0x0050C253) and ClassCommand (0x0050A434) as `mov edx,<name> ; mov ecx,esi ; call` (EDX = the name string pointer returned by a virtual call, nothing pushed).
//
//   uint32_t __fastcall RemoveCUIAction(void* this /*ECX*/, uint32_t name /*EDX*/);      // a TRUE register convention: ECX AND EDX are inputs; plain RET, no stack argument
//
//   engine = [[0x006A8C64] + 0x98];                                  // g_pSysInterface read FIRST (mov eax,[g]), the engine object loaded later (ECX), the vtable [this] after that (EDI)
//   vt     = [this];
//   msg    = 0x004206E0(engine, 0x00687F98, 0, 0x0068E0BC, 0x3A);    // __thiscall, FOUR stack arguments (RET 0x10); pushed 0x3A, 0x68E0BC, 0, 0x687F98 in that order
//   return vt[70](this, msg, name, 0);                               // call [edi+0x118]: __thiscall, THREE stack arguments (RET 0xC, target 0x0043E4A0); pushed 0, EDX, then the result
//
// The two pushes `push 0 ; push edx` at the top belong to the slot-70 call (4206E0 pops exactly the four arguments pushed after them): the PS2 twin reads
// `(**(vtable + 0x11C))(this, RegisterZMsg(...), name, 0)`.
// EAX: the result of the slot-70 call (whatever that leaves). EDX is an input, so `entryEax` is impossible; the original's EAX at the slot-70 call is the 0x004206E0 result, which is what
// the naked preload thunk loads (the slot target can be overridden and return without writing EAX). 0x004206E0 itself writes all of EAX on every path (its first instruction loads EAX;
// the ending `mov ax,si/bx` keeps bits 8..31 from its own computation), so a plain call keeps its result.
// Address-of globals: 0x00687F98 and 0x0068E0BC (passed as immediates, h2::gaddr). Global read: 0x006A8C64 (pointer, unchecked).
// Verified in the function lab (tests/lab/RemoveCUIAction.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov edx,fn ; mov ecx,self ; mov eax,eaxIn ; push a3 ; push a2 ; push a1 ; call edx   -- a __thiscall virtual method with three stack arguments (RET 0xC) that may return without writing EAX
__declspec(naked) uint32_t __stdcall RemoveCUIAction_Call3(uintptr_t /*fn*/, void* /*self*/, uint32_t /*eaxIn*/, uint32_t /*a1*/, uint32_t /*a2*/, uint32_t /*a3*/) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        call edx
        ret  24
    }
}
} // namespace

uint32_t __fastcall RemoveCUIAction(void* self, uint32_t name) {
    const void* const sys = h2::gp(0x006A8C64);
    const void* const engine = h2::rdp(sys, 0x98);
    const uint32_t vt = h2::rd<uint32_t>(self, 0);
    const uint32_t msg = h2::callThis<uint32_t>(0x004206E0, engine,
        static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::gaddr(0x00687F98))), 0u,
        static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::gaddr(0x0068E0BC))), 0x3Au);
    const uintptr_t fn = static_cast<uintptr_t>(h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0x118));
    return RemoveCUIAction_Call3(fn, self, msg, msg, name, 0u);
}

} // namespace h2::impl
