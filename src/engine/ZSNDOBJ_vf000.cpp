// ZSNDOBJ vtable slot 0 -- 0x00454D10 -- (re)initialise the sound object's emitter (this+8) according to bit 0 of this+0x14.
//
//   uint32_t __thiscall ZSNDOBJ_vf000(ZSNDOBJ* this);            // plain RET, no stack arguments; EAX = the result of the LAST call (both callees write EAX fully, see below)
//
// emitter = this->+8   (re-read before EVERY call, as the original loads `mov ecx,[esi+8]` each time)
// if ((this->+0x14 & 1) == 0) {
//     0x005BBCE0(emitter, 0, 0, 0);                              // __thiscall, RET 0xC
//     v = {0, 0, 0};  0x005BA9B0(emitter, &v);                   // __thiscall, RET 4 (copies the vector to emitter+0x40, clamps small values)
//     return 0x005BBCC0(emitter, 0);                             // __thiscall, RET 4: `mov eax,[esp+4]; ...; ret 4` -> EAX = its argument
// }
// if ([[0x006A8C64] + 0x189C] != 0) f = [this->+0x18]->0x50 * 2;      // fld dword [..]; fadd st0,st0; fstp dword [local]  (x87, in __asm)
// else                              f = 200.0f (0x43480000);
// 0x005BBCC0(emitter, f);                                        // result ignored
// v = {f, f, f};  0x005BA9B0(emitter, &v);                       // the float is re-read from the local as raw bits
// v = {0, 0, 0};  return 0x005BBD00(emitter, &v);                // __thiscall, RET 4; EAX = v[2] (= 0 here) through `mov eax,[eax+8]`
//
// The original's frame is `sub esp,0x1c` (a float slot and a 12-byte vector slot (path 1: the top 12 bytes, path 2: 0x18 bytes below the return address)); all callees only READ the vector
// (12 bytes), so a 3-dword local is enough. Callee-EAX: 0x005BBCC0 and 0x005BBD00 write the full EAX on their only path (`mov eax,[esp+4]` / `mov eax,[eax+8]`).
// Global read: 0x006A8C64 (pointer; the dword at +0x189C is only tested). Verified in the function lab (tests/lab/ZSNDOBJ_vf000.cpp), at precision control 24, 53 and 64. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// fld dword ptr [src] ; fadd st(0),st(0) ; fstp dword ptr [dst]
void ZSNDOBJ_vf000_Double(const void* src, void* dst) {
    __asm {
        mov eax, src
        mov ecx, dst
        fld dword ptr [eax]
        fadd st(0), st(0)
        fstp dword ptr [ecx]
    }
}
} // namespace

uint32_t __fastcall ZSNDOBJ_vf000(void* self, void* /*edx*/) {
    uint32_t v[3];
    if ((h2::rd<uint8_t>(self, 0x14) & 1u) == 0) {
        h2::callThis<uint32_t>(0x005BBCE0, h2::rdp(self, 8), 0u, 0u, 0u);
        v[0] = 0; v[1] = 0; v[2] = 0;
        h2::callThis<uint32_t>(0x005BA9B0, h2::rdp(self, 8), static_cast<const void*>(v));
        return h2::callThis<uint32_t>(0x005BBCC0, h2::rdp(self, 8), 0u);
    }
    uint32_t f;
    if (h2::rd<uint32_t>(h2::gp(0x006A8C64), 0x189C) != 0) {
        ZSNDOBJ_vf000_Double(reinterpret_cast<const uint8_t*>(h2::rdp(self, 0x18)) + 0x50, &f);
    } else {
        f = 0x43480000u;
    }
    h2::callThis<uint32_t>(0x005BBCC0, h2::rdp(self, 8), f);
    const uint32_t g = *reinterpret_cast<volatile uint32_t*>(&f);
    v[0] = g; v[1] = g; v[2] = g;
    h2::callThis<uint32_t>(0x005BA9B0, h2::rdp(self, 8), static_cast<const void*>(v));
    v[0] = 0; v[1] = 0; v[2] = 0;
    return h2::callThis<uint32_t>(0x005BBD00, h2::rdp(self, 8), static_cast<const void*>(v));
}

} // namespace h2::impl
