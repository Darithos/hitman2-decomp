// ZItemTemplateWeapon_ctor -- 0x00474C60 -- constructor: run the base constructor 0x004729F0 with the three stack arguments, install the vtable 0x00649000, initialise the fields,
// construct two helper objects (0x1C bytes each, allocated with 0x004DFA10, constructed with 0x005ADE50) and read four 16-bit properties through the engine object
// [g_pSysInterface+0x98] with 0x004206E0. EAX = this.
//
//   ZItemTemplateWeapon* __thiscall ZItemTemplateWeapon_ctor(ZItemTemplateWeapon* this, uint32_t a1, uint32_t a2, uint32_t a3);   // RET 12; EAX = this (ESI = ECX at entry)
//
// callThis(0x004729F0, this, a1, a2, a3)                          base ctor (RET 12), result ignored
// [+0]=0x649000; [+0x117]=[+0x11B]=[+0x11F]=0; callThis(0x005C2BE0, this+0xF3)   (identity-transform init, plain RET, result ignored; writes this+0xF3 .. +0x116)
// [+0x123]=[+0x127]=0; byte[+0xE0]=0; byte[+0xE1]=1; [+0xDC]=0x3F000000; [+0xEF]=0; byte[+0xE2]=0
// p = cdecl 0x004DFA10(0x1C); h = p ? thiscall 0x005ADE50(p, 8, 0) : 0; [+0xBC]=h; [+0xB4]=[+0xB8]=[+0xC0..+0xD8 step 4]=0
// p = cdecl 0x004DFA10(0x1C); h = p ? thiscall 0x005ADE50(p, 2, 0) : 0; [+0xE3]=h; [+0xE7]=0; [+0x84..+0xB0 step 4]=0
// four times: ecx = [[g_pSysInterface (0x6A8C64)] + 0x98]  (g_pSysInterface re-read each time, as the original does);
//   word [+0x7C/+0x7E/+0x80/+0x82] = (uint16_t) thiscall 0x004206E0(ecx, key, 0, 0x0068727C, line)   (RET 16; key = 0x687408 / 0x6873E8 / 0x6873C8 / 0x6873AC; line = 0x5FB..0x5FE)
// Fields at odd offsets (+0xE3, +0xEF, +0x117 ...) are unaligned dword stores.
// The MSVC 6 exception frame of the original (push -1 / handler 0x62DD4E / fs:[0]) is not reproduced (not observable unless an exception propagates).
// Verified in the function lab (tests/lab/ZItemTemplateWeapon_ctor.cpp).
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZItemTemplateWeapon_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    uint8_t* const b = static_cast<uint8_t*>(self);
    h2::callThis<uint32_t>(0x004729F0, self, a1, a2, a3);
    h2::wr<uint32_t>(self, 0x00, 0x00649000u);
    h2::wr<uint32_t>(self, 0x117, 0u);
    h2::wr<uint32_t>(self, 0x11B, 0u);
    h2::wr<uint32_t>(self, 0x11F, 0u);
    h2::callThis<uint32_t>(0x005C2BE0, b + 0xF3);
    h2::wr<uint32_t>(self, 0x123, 0u);
    h2::wr<uint32_t>(self, 0x127, 0u);
    h2::wr<uint8_t>(self, 0xE0, 0);
    h2::wr<uint8_t>(self, 0xE1, 1);
    h2::wr<uint32_t>(self, 0xDC, 0x3F000000u);
    h2::wr<uint32_t>(self, 0xEF, 0u);
    h2::wr<uint8_t>(self, 0xE2, 0);

    const uint32_t p1 = h2::callCdecl<uint32_t>(0x004DFA10, 0x1Cu);
    uint32_t h1 = 0u;
    if (p1 != 0u) h1 = h2::callThis<uint32_t>(0x005ADE50, reinterpret_cast<const void*>(static_cast<uintptr_t>(p1)), 8u, 0u);
    h2::wr<uint32_t>(self, 0xBC, h1);
    h2::wr<uint32_t>(self, 0xB4, 0u);
    h2::wr<uint32_t>(self, 0xB8, 0u);
    for (uint32_t o = 0xC0; o <= 0xD8; o += 4) h2::wr<uint32_t>(self, o, 0u);

    const uint32_t p2 = h2::callCdecl<uint32_t>(0x004DFA10, 0x1Cu);
    uint32_t h2v = 0u;
    if (p2 != 0u) h2v = h2::callThis<uint32_t>(0x005ADE50, reinterpret_cast<const void*>(static_cast<uintptr_t>(p2)), 2u, 0u);
    h2::wr<uint32_t>(self, 0xE3, h2v);
    h2::wr<uint32_t>(self, 0xE7, 0u);
    for (uint32_t o = 0x84; o <= 0xB0; o += 4) h2::wr<uint32_t>(self, o, 0u);

    static const uint32_t keys[4] = {0x00687408u, 0x006873E8u, 0x006873C8u, 0x006873ACu};
    for (uint32_t k = 0; k < 4; ++k) {
        const void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
        const uint32_t r = h2::callThis<uint32_t>(0x004206E0, eng, keys[k], 0u, 0x0068727Cu, 0x5FBu + k);
        h2::wr<uint16_t>(self, 0x7C + 2 * k, static_cast<uint16_t>(r));
    }
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
