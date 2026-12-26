// CWeaponAmmo_SetupBulletDisplay -- 0x00560A20 -- CWeaponAmmo::SetupBulletDisplay() (weaponammo.cpp; PS2 twin CWeaponAmmo::SetupBulletDisplay agrees on every
// call shape). W = [this+0x76] (the weapon). [this+0x11A] = (W->vf203()->vf196() is 8 or 9); OSD [this+0x16E]: SetAmmoNum 0x00563540(0); if [this+0x11A] the
// function ends. Otherwise kind = W->vf192()->vf196(), 5 when strcasecmp 0x00619070(W->name [W+4] or "<NONAME>" 0x00684A94, 0x0068EC5C) == 0;
// n = W->vf208(); [this+0x119] = n > 15; [this+0x122] = n; 0x00560C30(this, W); m = W->vf206(); [this+0x106] = m; if (m > n' || m < 0) ([this+0x76])->vf207(n'),
// [this+0x106] = [this+0x122] (n' = [this+0x122] re-read after the call); SetAmmoType 0x00563400(OSD, kind, [this+0x119], [this+0x106]);
// f = g_pSysInterface->vf064(); f->vtbl[66](f, this+0x10A, 0x00684434, 0x00560C30(this, W)) (a __cdecl variadic virtual: `this` pushed, caller pops 0x10);
// T = [this+0xFE] (re-read before each call): T->vf149(this+0x10A); T->vf139(0); T->vf143(2).
//
//   uint32_t __thiscall CWeaponAmmo_SetupBulletDisplay(void* this);     // plain RET, no stack argument
//   EAX: early path: (EAX of 0x00563540 & 0xFFFFFF00) | [this+0x11A] (`mov al,byte`; 0x00563540 writes all of EAX on every path: `mov eax,[ecx+0x615]` ...);
//   main path: the result of T->vf143(2), entered with EAX = T's vtable pointer as in the original (`mov eax,[esi] ; ... ; call [eax+0x23C]`) through a naked
//   preload thunk (callee-EAX rule: T is a loaded pointer, any class).
// Pop counts: every call pops exactly its pushes (the census lists SPLIT-FAR / SPLIT-WIDE-NEAR chains for this function: the PS2 twin gives vf207 1, vf149 1,
// vf139 1, vf143 1 argument and the variadic f->vtbl[66] 4 cdecl arguments; slot 203 / 192 / 208 / 206 take none). Receivers: W (slots 203, 192, 208, 206, 207),
// T (149, 139, 143) of classes not proven from the code here. Global g_pSysInterface 0x006A8C64 read once (unchecked pointer).
// Verified in the function lab (tests/lab/CWeaponAmmo_SetupBulletDisplay.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// __fastcall(T, edx, a): T->vf143(a) (__thiscall, RET 4) entered with EAX = T's vtable pointer, as the original does; returns its EAX.
__declspec(naked) uint32_t __fastcall CWeaponAmmo_SetupBulletDisplay_Vf143(void* /*t*/, void* /*edx*/, uint32_t /*a*/) {
    __asm {
        mov  eax, dword ptr [ecx]
        push dword ptr [esp + 4]
        call dword ptr [eax + 23Ch]
        ret  4
    }
}
} // namespace

uint32_t __fastcall CWeaponAmmo_SetupBulletDisplay(void* self, void* /*edx*/) {
    uint8_t* const s = static_cast<uint8_t*>(self);
    void* const w = h2::rdp(self, 0x76);
    const uint32_t t = h2::vcall<uint32_t>(h2::vcall<void*>(w, 203), 196);
    h2::wr<uint8_t>(self, 0x11A, (t == 9 || t == 8) ? 1 : 0);
    const uint32_t r = h2::callThis<uint32_t>(0x00563540, h2::rdp(self, 0x16E), 0u);
    const uint8_t done = h2::rd<uint8_t>(self, 0x11A);
    if (done != 0) return (r & 0xFFFFFF00u) | done;

    uint32_t kind = h2::vcall<uint32_t>(h2::vcall<void*>(w, 192), 196);
    uint32_t name = h2::rd<uint32_t>(w, 4);
    if (name == 0) name = 0x00684A94u;                                   // "<NONAME>"
    if (h2::callCdecl<uint32_t>(0x00619070, name, 0x0068EC5Cu) == 0) kind = 5;
    const int32_t n = h2::vcall<int32_t>(w, 208);
    h2::wr<uint8_t>(self, 0x119, n > 15 ? 1 : 0);
    h2::wr<int32_t>(self, 0x122, n);
    h2::callThis<uint32_t>(0x00560C30, self, w);
    const int32_t m = h2::vcall<int32_t>(w, 206);
    const int32_t cur = h2::rd<int32_t>(self, 0x122);
    h2::wr<int32_t>(self, 0x106, m);
    if (m > cur || m < 0) {
        h2::vcall<uint32_t>(h2::rdp(self, 0x76), 207, cur);
        h2::wr<uint32_t>(self, 0x106, h2::rd<uint32_t>(self, 0x122));
    }
    const uint32_t v106 = h2::rd<uint32_t>(self, 0x106);
    void* const osd = h2::rdp(self, 0x16E);
    h2::callThis<uint32_t>(0x00563400, osd, kind, (uint32_t)h2::rd<uint8_t>(self, 0x119), v106);

    void* const f = h2::vcall<void*>(h2::gp(0x006A8C64), 64);
    const uint32_t fvt = h2::rd<uint32_t>(f, 0);
    const uint32_t cnt = h2::callThis<uint32_t>(0x00560C30, self, w);
    typedef uint32_t(__cdecl * Fmt)(void*, void*, uint32_t, uint32_t);
    const Fmt fmt = reinterpret_cast<Fmt>(static_cast<uintptr_t>(h2::rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(fvt)), 0x108)));
    fmt(f, s + 0x10A, 0x00684434u, cnt);

    h2::vcall<uint32_t>(h2::rdp(self, 0xFE), 149, s + 0x10A);
    h2::vcall<uint32_t>(h2::rdp(self, 0xFE), 139, 0u);
    return CWeaponAmmo_SetupBulletDisplay_Vf143(h2::rdp(self, 0xFE), nullptr, 2u);
}

} // namespace h2::impl
