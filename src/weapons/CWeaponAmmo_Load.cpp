// CWeaponAmmo_Load -- 0x005614F0 -- reads the ammo HUD element's state back from a save stream (mirror of CWeaponAmmo_Save 0x00561390): clears flag 0x40 of this+0x8, re-reads
// the input setup (0x005606D0 with this->vf9()), then reads the dword this+0x72, the bytes 0x119 / 0x11A / 0x11B / 0x11D / 0x11C, the dword 0x122, four geometry references
// turned into pointers (0x00424330 on the engine object) stored to 0x76 / 0xFA / 0xFE / 0x102, and six 12-byte vectors this+0x126 .. this+0x162.
//
//   uint32_t __thiscall CWeaponAmmo_Load(void* this, ZStream* s);   // RET 4
//
//   x = this->vf9()                       (slot 0x24/4 = 9 of this, no stack args; its EAX is passed on: called through a naked thunk entered with EAX = this's vtable, as in the original)
//   0x005606D0(this, x)                   (CWeaponAmmo_ReadInput: __thiscall, RET 4)
//   callees on s (all __thiscall, RET 4, return s in all of EAX): 0x0042BDE0 (read dword into *p), 0x0042BE20 (read byte), 0x0042BEA0 (read 12 bytes);
//   0x00424330 (GeomRefToPtr: __thiscall on [[g_pSysInterface]+0x98], RET 4 via 0x00428470; g_pSysInterface re-read before each). The ref is read into the frame dword the
//   original reserves with `push ecx`.
// EAX: `mov al,1` after the last 0x0042BEA0 call: (its result & ~0xFF) | 1.
// Verified in the function lab (tests/lab/CWeaponAmmo_Load.cpp). Not hooked.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,[ecx] ; call [eax+0x24]
__declspec(naked) uint32_t __stdcall CWAL_V9(void* /*obj*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        call dword ptr [eax + 0x24]
        ret  4
    }
}
} // namespace

uint32_t __fastcall CWeaponAmmo_Load(void* self, void* /*edx*/, void* s) {
    uint8_t* const p = (uint8_t*)self;
    h2::wr<uint32_t>(self, 0x8, h2::rd<uint32_t>(self, 0x8) & 0xFFFFFFBFu);
    const uint32_t x = CWAL_V9(self);
    h2::callThis<uint32_t>(0x005606D0, self, x);
    h2::callThis<uint32_t>(0x0042BDE0, s, p + 0x72);
    static const uint32_t bytesAt[5] = {0x119, 0x11A, 0x11B, 0x11D, 0x11C};
    for (uint32_t off : bytesAt) h2::callThis<uint32_t>(0x0042BE20, s, p + off);
    h2::callThis<uint32_t>(0x0042BDE0, s, p + 0x122);
    static const uint32_t geomsAt[4] = {0x76, 0xFA, 0xFE, 0x102};
    for (uint32_t off : geomsAt) {
        volatile uint32_t ref;
        h2::callThis<uint32_t>(0x0042BDE0, s, (uint32_t*)&ref);
        const uint32_t g = h2::callThis<uint32_t>(0x00424330, h2::rdp(h2::gp(0x006A8C64), 0x98), (uint32_t)ref);
        h2::wr<uint32_t>(self, off, g);
    }
    uint32_t r = 0;
    for (uint32_t off = 0x126; off <= 0x162; off += 0xC) r = h2::callThis<uint32_t>(0x0042BEA0, s, p + off);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
