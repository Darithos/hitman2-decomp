// CWeaponAmmo_Draw -- 0x00561240 -- draws the ammo display of the HUD: when visible (byte this+0x11D) and set up (this+0x76), builds an identity 3x3 matrix in the frame and asks
// up to nine child objects to draw themselves (slot 55 each) with (render, camera, &matrix, this+position).
//
//   uint32_t __thiscall CWeaponAmmo_Draw(void* this, ZRender* r, ZCAMERA* cam, const float* c, const float* d);   // RET 16 (PS2: CWeaponAmmo::Draw(ZRender*, ZCAMERA*, float const*, float const*); c and d unused)
//
//   if (!byte[this+0x11D]) return (entryEax & ~0xFF)                                   (`mov al,[esi+0x11D]` is the only EAX write)
//   if ([this+0x76] == 0) return 0
//   m = 0x005C2BE0(&frame)                                                             (identity matrix ctor, __thiscall RET 0, `xor eax,eax`: returns 0 in all of EAX)
//   if (!byte[this+0x11B]) { [this+0x172].vf55(r,cam,m,this+0x132) ; [this+0x176].vf55(r,cam,m,this+0x132) ; eax = [this+0xFA].vf55(r,cam,m,this+0x126) }
//   else eax = (eax & ~0xFF) | byte[this+0x11B]
//   if (byte[this+0x11A]) return (eax & ~0xFF) | byte[this+0x11A]
//   if (byte[this+0x119]) { [this+0x182].vf55(.., this+0x162) ; [this+0x186].vf55(.., this+0x162) ; [this+0x102].vf55(.., this+0x156) }
//   [this+0x17A].vf55(.., this+0x14A) ; [this+0x17E].vf55(.., this+0x14A) ; return [this+0xFE].vf55(.., this+0x13E)
//
// EAX: partial (AL) writes over the caller's EAX / over a slot-55 result, so the second parameter is `entryEax` and every slot-55 call goes through a naked thunk that enters the
// callee with EAX = the receiver's vtable pointer, as the original does (`mov eax,[ecx] ; ... ; call [eax+0xDC]`): the results reach EAX (callee-EAX rule).
// Slot 55 (0xDC/4) of loaded pointers: receiver unknown slot 55 (audit pop set {0..5}); 4 dwords are pushed and the original's epilogue / its ESP-relative `lea edx,[esp+0x14]`
// balance only when each call pops 16: mocked so.
// Verified in the function lab (tests/lab/CWeaponAmmo_Draw.cpp). Not hooked.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,[ecx] ; push d,c,b,a ; call [eax+0xDC]
__declspec(naked) uint32_t __stdcall CWAD_V55(void* /*obj*/, uint32_t /*a*/, uint32_t /*b*/, void* /*m*/, void* /*pos*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        call dword ptr [eax + 0xDC]
        ret  20
    }
}
} // namespace

uint32_t __fastcall CWeaponAmmo_Draw(void* self, uint32_t entryEax, uint32_t r, uint32_t cam, uint32_t /*c*/, uint32_t /*d*/) {
    uint32_t m[9];                                    // the original's `sub esp,0x24`
    uint8_t* const s = (uint8_t*)self;
    uint8_t x = h2::rd<uint8_t>(self, 0x11D);
    if (x == 0) return entryEax & 0xFFFFFF00u;
    if (h2::rd<uint32_t>(self, 0x76) == 0) return 0u;
    uint32_t eax = h2::callThis<uint32_t>(0x005C2BE0, m);
    x = h2::rd<uint8_t>(self, 0x11B);
    if (x == 0) {
        CWAD_V55(h2::rdp(self, 0x172), r, cam, m, s + 0x132);
        CWAD_V55(h2::rdp(self, 0x176), r, cam, m, s + 0x132);
        eax = CWAD_V55(h2::rdp(self, 0xFA), r, cam, m, s + 0x126);
    } else {
        eax = (eax & 0xFFFFFF00u) | x;
    }
    x = h2::rd<uint8_t>(self, 0x11A);
    if (x != 0) return (eax & 0xFFFFFF00u) | x;
    if (h2::rd<uint8_t>(self, 0x119) != 0) {
        CWAD_V55(h2::rdp(self, 0x182), r, cam, m, s + 0x162);
        CWAD_V55(h2::rdp(self, 0x186), r, cam, m, s + 0x162);
        CWAD_V55(h2::rdp(self, 0x102), r, cam, m, s + 0x156);
    }
    CWAD_V55(h2::rdp(self, 0x17A), r, cam, m, s + 0x14A);
    CWAD_V55(h2::rdp(self, 0x17E), r, cam, m, s + 0x14A);
    return CWAD_V55(h2::rdp(self, 0xFE), r, cam, m, s + 0x13E);
}

} // namespace h2::impl
