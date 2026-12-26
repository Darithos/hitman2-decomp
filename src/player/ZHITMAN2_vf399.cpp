// ZHITMAN2 vtable slot 399 -- 0x00513620 -- return the low byte of a virtual call (slot 319 of this), or-ed with (g_pSysInterface->0x170C->0xF5 != 0) and this->0x70.
//
//   uint32_t __thiscall ZHITMAN2_vf399(ZHITMAN2* this);     // RET
//
// eax = this->vf319();                                       // `mov eax,[esi]; call [eax+0x4fc]`: EAX at the call = the vtable pointer, ECX = this
// cam = g_pSysInterface->0x170C;                             // global POINTER, used unchecked
// cl  = (cam->0xF5 != 0);                                     // `test ecx,ecx; setnz cl`
// al  = (byte)eax | cl;  al |= (byte)this->0x70;              // only AL is written here; bits 8..31 stay the callee's
// return (eax & 0xFFFFFF00) | al;
//
// Callee-EAX: slot 319 of ZHITMAN2 resolves to 0x0045B790 (ZLNKWHANDS_vf319: `mov al,[ecx+0x3dc]; ret`), which writes only AL, so bits 8..31 of the
// result are the EAX the original had AT THE CALL: the vtable pointer. The call therefore goes through the naked thunk ZHITMAN2_vf399_CallThisEax, which
// loads ECX (this) and EAX (the vtable pointer) like the original. Verified in the function lab (tests/lab/ZHITMAN2_vf399.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov edx, fn ; mov ecx, ecxv ; mov eax, eaxIn ; call edx -- an original __thiscall method with no stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZHITMAN2_vf399_CallThisEax(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]             // fn
        mov  ecx, [esp + 8]             // this
        mov  eax, [esp + 12]            // EAX at the call: the vtable pointer
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZHITMAN2_vf399(void* self, void* /*edx*/) {
    const uint32_t vtable = h2::rd<uint32_t>(self, 0x0);
    const uintptr_t fn = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vtable)), 0x4FC);
    uint32_t eax = ZHITMAN2_vf399_CallThisEax(fn, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)), vtable);
    const void* const sys = h2::gp(0x006A8C64);
    const void* const cam = h2::rdp(sys, 0x170C);
    const uint8_t cl = h2::rd<uint32_t>(cam, 0xF5) != 0 ? 1u : 0u;
    uint8_t al = static_cast<uint8_t>(eax) | cl;
    al = static_cast<uint8_t>(al | h2::rd<uint8_t>(self, 0x70));
    return (eax & 0xFFFFFF00u) | al;
}

} // namespace h2::impl
