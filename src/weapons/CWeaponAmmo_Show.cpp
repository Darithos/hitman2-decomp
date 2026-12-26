// CWeaponAmmo_Show -- 0x00560EC0 -- weapon ammo display: show (BL != 0) or hide (BL == 0) the ammo number control and remember the flag in this+0x11D.
//
//   uint32_t __thiscall CWeaponAmmo_Show(void* this, uint8_t show);   // RET 4; `show` is the byte at [esp+4] (only AL-sized: `mov bl,[esp+8]`)
//   if (show) { if (this+0x76 == 0) { this+0x11D = show ; return 0 ; }
//               0x00563540(this+0x16E, this+0x106) ;                         // ZOnScreenDisplay_SetAmmoNum, __thiscall, RET 4
//               r = vcall(this, slot 22 (+0x58), 0x10) ; }                    // 1 stack arg; EAX at the call = SetAmmoNum's result
//   else      { 0x00563540(this+0x16E, 0) ; r = vcall(this, slot 23 (+0x5C), 0x10, 0) ; }   // 2 stack args; EAX at the call = the vtable pointer ([esi])
//   this+0x11D = show ; return r ;
//   EAX AT THE RET: 0 when show && this+0x76 == 0 (EAX = the zero just tested), else the virtual call's result in full. Callee-EAX rule: both virtual calls go through naked preload thunks
//   (EAX = the original's EAX at the call: 0x00563540's result resp. the vtable pointer), the lab mocks of the slots are naked pass-throughs.
// Vtable slots read from the call operands (+0x58 / 4 = 22, +0x5C / 4 = 23); the vtable of the receiver class is not known (no constructor store was looked up). Arities: 1 and 2 stack args as pushed.
// Verified in tests/lab/CWeaponAmmo_Show.cpp. Not hooked.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;

namespace {
// mov ecx,[esp+4] ; mov eax,[esp+8](eaxIn) ; mov edx,[ecx] ; push 0x10 ; call [edx+0x58]
__declspec(naked) uint32_t __stdcall Show_Call22(void* /*obj*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        push 0x10
        call dword ptr [edx + 0x58]
        ret  8
    }
}
// mov ecx,[esp+4] ; mov eax,[ecx] ; push 0 ; push 0x10 ; call [eax+0x5C]   (EAX = the vtable pointer at the call)
__declspec(naked) uint32_t __stdcall Show_Call23(void* /*obj*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push 0
        push 0x10
        call dword ptr [eax + 0x5C]
        ret  4
    }
}
} // namespace

uint32_t __fastcall CWeaponAmmo_Show(void* self, void* /*edx*/, uint32_t showArg) {
    const uint8_t show = static_cast<uint8_t>(showArg);
    uint32_t r;
    if (show != 0) {
        if (rd<uint32_t>(self, 0x76) == 0) {
            wr<uint8_t>(self, 0x11D, show);
            return 0u;
        }
        const uint32_t ammo = rd<uint32_t>(self, 0x106);
        void* const disp = h2::rdp(self, 0x16E);
        const uint32_t r0 = h2::callThis<uint32_t>(0x00563540, disp, ammo);
        r = Show_Call22(self, r0);
    } else {
        void* const disp = h2::rdp(self, 0x16E);
        h2::callThis<uint32_t>(0x00563540, disp, 0u);
        r = Show_Call23(self);
    }
    wr<uint8_t>(self, 0x11D, show);
    return r;
}

} // namespace h2::impl
