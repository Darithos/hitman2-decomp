// ZCONTROL vtable slot 191 -- 0x004BF830 -- store the geometry REFERENCE of an object (GeomPtrToRef) into one of four fields of this (0x78 / 0x7C / 0x80 / 0x84), chosen by the second argument.
//
//   uint32_t __thiscall ZCONTROL_vf191(ZCONTROL* this, uint32_t a1, uint32_t a2);     // RET 8; EAX = the stored reference, or a2-1 for an unknown selector
//
//   k = a2 - 1;                                                   // `mov eax,[esp+8]; dec eax` (a2 is the SECOND argument; a1 is the object pointer converted)
//   if (k > 3 /* unsigned */) return k;                           // `ja`: EAX = a2-1 (full 32 bits), nothing stored
//   sys = [0x006A8C64];                                           // g_pSysInterface (POINTER, unchecked), then sys->0x98 = the engine object
//   ref = 0x00424310(sys->0x98 /*ECX*/, a1);                      // GeomPtrToRef, __thiscall, 1 stack arg (RET 4)
//   this[{0x78,0x7C,0x80,0x84}[k]] = ref;                         // jump table 0x004BF8C0: k = 0..3
//   return ref;                                                   // EAX = the callee's result (0x00424310 -> 0x004283E0 writes EAX on every path: `mov eax,[esp+4]` first)
//
// Global read: 0x006A8C64 (pointer). Verified in the function lab (tests/lab/ZCONTROL_vf191.cpp): every table target is executed. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZCONTROL_vf191(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    const uint32_t k = a2 - 1u;
    if (k > 3u) return k;
    static const uint32_t kField[4] = {0x78, 0x7C, 0x80, 0x84};
    const uint32_t ref = h2::callThis<uint32_t>(0x00424310, h2::rdp(h2::gp(0x006A8C64), 0x98), a1);
    h2::wr<uint32_t>(self, kField[k], ref);
    return ref;
}

} // namespace h2::impl
