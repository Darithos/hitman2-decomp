// ZOnScreenDisplay_SetAmmoType -- 0x00563400 -- on-screen display: selects the ammo-type slot index from a weapon/ammo kind (a 12-way jump table), stores the flag, refreshes the ammo
// number and the large-ammo display.
//
//   uint32_t __thiscall ZOnScreenDisplay_SetAmmoType(void* this, uint32_t kind, uint32_t flag, uint32_t count);   // RET 12; EAX = the 0x005639E0 result (full)
//
//   i = (int)[this+0x611]
//   if (i > -1) { **(this + i*0x2C + 0x1D9) = 0 ; i = (int)[this+0x611] (re-read: the first store may alias it) ; **(this + i*0x2C + 0x205) = 0 }       (two pointer fields of a 0x2C-byte record array)
//   [this+0x611] = table(kind - 1):  1->0x12, 2->2, 3->6, 4->8, 5->0xA, 6->0xE, 7->4, 8->0xC, 9->0x10, 10->0xE, 11->0, 12->0x14, otherwise 0xFFFFFFFF      (jump table at 0x00563510: jump table -> switch)
//   [this+0x60E] = (byte)flag
//   r1 = 0x00563540(this, (flag & 0xFF) ? 1 : count)                        (thiscall, 1 stack arg, RET 4; entered with EAX = kind - 1)
//   r2 = 0x005639E0(this, flag)                                             (thiscall, 1 stack arg = the FULL flag dword, RET 4; entered with EAX = r1)
//   [this+0x60D] = 1 (byte) ; return r2
//
// Callee-EAX: both callees are called through preload thunks with the original's EAX (their results are passed on / returned); the lab mocks pass entry EAX through. Verified in the
// function lab (tests/lab/ZOnScreenDisplay_SetAmmoType.cpp). Not hooked.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov edx,fn ; mov ecx,ecxv ; mov eax,eaxIn ; push a ; call edx       (__thiscall callee with one stack arg that may return without writing EAX)
__declspec(naked) uint32_t __stdcall ZOnScreenDisplay_SetAmmoType_CallEax1(uintptr_t /*fn*/, void* /*ecxv*/, uint32_t /*eaxIn*/, uint32_t /*a*/) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        push dword ptr [esp + 16]
        call edx
        ret  16
    }
}
} // namespace

uint32_t __fastcall ZOnScreenDisplay_SetAmmoType(void* self, void* /*edx*/, uint32_t kind, uint32_t flag, uint32_t count) {
    int32_t i = (int32_t)h2::rd<uint32_t>(self, 0x611);
    if (i > -1) {
        void* const p = h2::rdp(self, (uint32_t)(i * 0x2C) + 0x1D9u);
        h2::wr<uint32_t>(p, 0, 0u);
        i = (int32_t)h2::rd<uint32_t>(self, 0x611);
        void* const q = h2::rdp(self, (uint32_t)(i * 0x2C) + 0x205u);
        h2::wr<uint32_t>(q, 0, 0u);
    }
    const uint32_t t = kind - 1u;
    uint32_t v = 0xFFFFFFFFu;
    if (t <= 11u) {
        switch (t) {
            case 0: v = 0x12; break;
            case 1: v = 0x02; break;
            case 2: v = 0x06; break;
            case 3: v = 0x08; break;
            case 4: v = 0x0A; break;
            case 5: v = 0x0E; break;
            case 6: v = 0x04; break;
            case 7: v = 0x0C; break;
            case 8: v = 0x10; break;
            case 9: v = 0x0E; break;
            case 10: v = 0x00; break;
            default: v = 0x14; break;
        }
    }
    h2::wr<uint32_t>(self, 0x611, v);
    h2::wr<uint8_t>(self, 0x60E, (uint8_t)flag);
    const uint32_t arg = ((flag & 0xFFu) != 0) ? 1u : count;
    const uint32_t r1 = ZOnScreenDisplay_SetAmmoType_CallEax1(h2::resolveCall(0x00563540), self, t, arg);
    const uint32_t r2 = ZOnScreenDisplay_SetAmmoType_CallEax1(h2::resolveCall(0x005639E0), self, r1, flag);
    h2::wr<uint8_t>(self, 0x60D, 1);
    return r2;
}

} // namespace h2::impl
