// ZScriptDll::InitRunTimeTypes -- 0x005D4BD0 -- registers the script DLL's run-time types: seven calls of this->vf042
// (vtable +0xA8, 8 stack arguments, RET 0x20) and five calls of this->vf043 (vtable +0xAC, 5 stack arguments, RET 0x14),
// with fixed .rdata/.data string addresses; two vf042 calls pass this->0x0C->0xA8 (+4).
//
//   uint32_t __thiscall ZScriptDll_InitRunTimeTypes(ZScriptDll* this);                         // plain RET, no stack argument
//
// Slot numbers are dword offsets from the vtable pointer stored at [this] (the receiver is always this, ESI).
// EAX at return: the result of the last vf043 call. Callee-EAX rule: every vf043 call is made through the naked preload
// thunk CallVf43Eax with the EAX the original has at that call (the 7th vf042 result, the vtable pointer, the previous
// vf043 result, the vtable pointer, the previous vf043 result; EDX = the vtable pointer), so a slot that leaves EAX
// untouched hands back the same value as in the original.
// Verified in the function lab (tests/lab/ZScriptDll_InitRunTimeTypes.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::rdp;

namespace {
// __cdecl(eaxIn, self, a, b, c, d, e): calls self->vf043(a, b, c, d, e) (callee pops 5) with EAX = eaxIn, EDX = vtable.
__declspec(naked) uint32_t __cdecl CallVf43Eax(uint32_t /*eaxIn*/, void* /*self*/, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t) {
    __asm {
        push dword ptr [esp + 28]
        push dword ptr [esp + 28]
        push dword ptr [esp + 28]
        push dword ptr [esp + 28]
        push dword ptr [esp + 28]
        mov  ecx, dword ptr [esp + 28]
        mov  eax, dword ptr [esp + 24]
        mov  edx, dword ptr [ecx]
        call dword ptr [edx + 0ACh]
        ret
    }
}
} // namespace

uint32_t __fastcall ZScriptDll_InitRunTimeTypes(void* self, void* /*edx*/) {
    h2::vcall<uint32_t>(self, 42, 0x0069C310u, 0x00699B70u, 0x006A537Cu, 0x006A537Cu, 3u, 4u, 1u, 0u);
    h2::vcall<uint32_t>(self, 42, 0x0069C300u, 0x00699B70u, 0x006A537Cu, 0x0069C304u, 3u, 4u, 1u, 0u);
    h2::vcall<uint32_t>(self, 42, 0x0069C2F4u, 0x00699B78u, 0x006A537Cu, 0x0069C2FCu, 3u, 4u, 1u, 0u);
    h2::vcall<uint32_t>(self, 42, 0x0069C2ECu, 0x00699B78u, 0x006A537Cu, 0x006A537Cu, 3u, 4u, 1u, 0u);
    h2::vcall<uint32_t>(self, 42, 0x0069C2E0u, 0u, 0u, 0u, 3u, 4u, 1u, 0u);
    h2::vcall<uint32_t>(self, 42, 0x00680DF4u, 0x00699B68u, 0x006A537Cu, 0x006A537Cu, 4u, 4u, 1u,
                        rd<uint32_t>(rdp(self, 0x0C), 0xA8));
    const uint32_t r7 = h2::vcall<uint32_t>(self, 42, 0x0069C2D4u, 0u, 0u, 0u, 4u, 0u, 1u,
                                            rd<uint32_t>(rdp(self, 0x0C), 0xA8) + 4u);
    CallVf43Eax(r7, self, 0x0069C2C8u, 0x006A537Cu, 0x00695DE8u, 0x0069C300u, 0x006A537Cu);
    const uint32_t r2 = CallVf43Eax(rd<uint32_t>(self, 0), self, 0x0069C2BCu, 0x0069C2C8u, 0x00695DE8u, 0x0069C300u, 0x0069C2C8u);
    CallVf43Eax(r2, self, 0x0069C2A8u, 0x006A537Cu, 0x0069C2B4u, 0u, 0u);
    const uint32_t r4 = CallVf43Eax(rd<uint32_t>(self, 0), self, 0x0069C290u, 0x006A537Cu, 0x0069C29Cu, 0u, 0u);
    return CallVf43Eax(r4, self, 0x0069C284u, 0x006A537Cu, 0x00695DE8u, 0u, 0u);
}

} // namespace h2::impl
