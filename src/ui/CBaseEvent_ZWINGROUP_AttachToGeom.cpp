// CBaseEvent_ZWINGROUP_AttachToGeom -- 0x00548A10 -- (inventorymenu.cpp) vtable method (only data reference: 0x0065B93C): call vf5 (slot at +0x14) of the object stored at
// g_pSysInterface->0x1704 with the address 0x00690BDC (a string in .data), and return its result.
//
//   uint32_t __thiscall CBaseEvent_ZWINGROUP_AttachToGeom(void* this);   // plain RET, no stack argument, ECX overwritten before it is read (`this` unused)
//
//   o = g_pSysInterface->0x1704;                  // g_pSysInterface = 0x006A8C64, read once; `mov eax,[g]` leaves EAX = the g_pSysInterface pointer
//   return o->vf5(0x00690BDC);                    // call [vt+0x14], one stack argument popped by the callee, ECX = o, EDX = o's vtable pointer
//
// Callee-EAX (R1): the result of the call is EAX at the ret, the receiver is a loaded pointer (any class), a callee may return without writing EAX, and EAX at the call is the
// g_pSysInterface pointer (EDX, not EAX, holds the vtable): the call goes through a naked preload thunk with that EAX. Slot 5 = displacement 0x14 / 4. The callee's RET 4 is inferred from
// the function doing no clean-up. No direct caller (vtable only): the convention comes from the asm (no stack argument, ECX unread).
// Verified in the function lab (tests/lab/CBaseEvent_ZWINGROUP_AttachToGeom.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,eaxIn ; mov edx,[ecx] ; push 0x690BDC ; call [edx+0x14]
__declspec(naked) uint32_t __stdcall AttachToGeom_Call(void* /*obj*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        push 0x00690BDC
        call dword ptr [edx + 0x14]
        ret  8
    }
}
} // namespace

uint32_t __fastcall CBaseEvent_ZWINGROUP_AttachToGeom(void* /*self*/, void* /*edx*/) {
    void* const sys = h2::gp(0x006A8C64);
    void* const obj = h2::rdp(sys, 0x1704);
    return AttachToGeom_Call(obj, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(sys)));
}

} // namespace h2::impl
