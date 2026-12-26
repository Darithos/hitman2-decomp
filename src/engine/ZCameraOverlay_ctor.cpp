// ZCameraOverlay_ctor -- 0x00447E30 -- constructor: run the base constructor (the ZCubeGrid constructor 0x00438A60), install the ZCameraOverlay vtable, set the overlay defaults,
// convert four degree fields to radians and finish with the matrix initialiser 0x005C2BE0 on this+0x44.
//
//   ZCameraOverlay* __thiscall ZCameraOverlay_ctor(ZCameraOverlay* this, uint32_t a1, uint32_t a2, uint32_t a3);      // RET 12; EAX = this
//
// callThis(0x00438A60, this, a1, a2, a3);                                       // base constructor (RET 12); its result is dead (EAX is zeroed right after)
// stores, in the original's order (all dword stores, unaligned offsets included):
//   [0x90]=40.0f [0x98]=80.0f [0x88]=1 [0x8C]=1 [0]=vtable 0x00644320 [0xC1]=0 [0xC5]=0 [0xC9]=-1.0f [0xCD]=0 [0xD1]=0 [0x94]=90.0f [0x9C]=90.0f [0x78]=1.0f [0x7C]=1.0f [0xD5]=1.0f
//   [0xA0]=0 [0xA4]=10.0f [0xA8]=0 [0xAC]=0 [0xB0]=0 [0xB4]=0
//   [0x90] = [0x90] * K  (FLD m32 / FMUL m32 [0x00640838] / FSTP m32; K = pi/180);   [0xB8]=1.0f [0xBD]=0.5f [0x74]=1000.0f [0x84]=0
//   [0x94] = [0x94] * K;  [0x98] = [0x98] * K;  [0x9C] = [0x9C] * K;   [0x68]=0 [0x6C]=0 [0x70]=0
// callThis(0x005C2BE0, this + 0x44);                                            // __thiscall, no stack args (RET 0); it writes the block at this+0x44 AFTER the stores above (order kept)
// return this;                                                                  // `mov eax,esi` after the last call: every path of the original writes EAX = this
//
// The four FLD/FMUL/FSTP triples run as inline x87 in the original's order (the live precision control applies). The MSVC 6 exception frame (push -1 / handler / fs:[0]) is not
// reproduced (not observable). Verified in the function lab (tests/lab/ZCameraOverlay_ctor.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZCameraOverlay_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    uint8_t* const o = static_cast<uint8_t*>(self);
    h2::callThis<uint32_t>(0x00438A60, self, a1, a2, a3);
    wr<uint32_t>(self, 0x90, 0x42200000u);
    wr<uint32_t>(self, 0x98, 0x42A00000u);
    wr<uint32_t>(self, 0x88, 1u);
    wr<uint32_t>(self, 0x8C, 1u);
    wr<uint32_t>(self, 0x00, 0x00644320u);
    wr<uint32_t>(self, 0xC1, 0u);
    wr<uint32_t>(self, 0xC5, 0u);
    wr<uint32_t>(self, 0xC9, 0xBF800000u);
    wr<uint32_t>(self, 0xCD, 0u);
    wr<uint32_t>(self, 0xD1, 0u);
    wr<uint32_t>(self, 0x94, 0x42B40000u);
    wr<uint32_t>(self, 0x9C, 0x42B40000u);
    wr<uint32_t>(self, 0x78, 0x3F800000u);
    wr<uint32_t>(self, 0x7C, 0x3F800000u);
    wr<uint32_t>(self, 0xD5, 0x3F800000u);
    wr<uint32_t>(self, 0xA0, 0u);
    wr<uint32_t>(self, 0xA4, 0x41200000u);
    wr<uint32_t>(self, 0xA8, 0u);
    wr<uint32_t>(self, 0xAC, 0u);
    wr<uint32_t>(self, 0xB0, 0u);
    wr<uint32_t>(self, 0xB4, 0u);
    wr<uint32_t>(self, 0xB8, 0x3F800000u);                  // (the original interleaves these three stores with the first x87 triple: disjoint bytes, no observable difference)
    wr<uint32_t>(self, 0xBD, 0x3F000000u);
    wr<uint32_t>(self, 0x74, 0x447A0000u);
    __asm {
        mov  esi, o
        fld  dword ptr [esi + 0x90]
        fmul dword ptr ds:[0x00640838]
        fstp dword ptr [esi + 0x90]
    }
    wr<uint32_t>(self, 0x84, 0u);
    __asm {
        mov  esi, o
        fld  dword ptr [esi + 0x94]
        fmul dword ptr ds:[0x00640838]
        fstp dword ptr [esi + 0x94]
        fld  dword ptr [esi + 0x98]
        fmul dword ptr ds:[0x00640838]
        fstp dword ptr [esi + 0x98]
        fld  dword ptr [esi + 0x9C]
        fmul dword ptr ds:[0x00640838]
        fstp dword ptr [esi + 0x9C]
    }
    wr<uint32_t>(self, 0x68, 0u);
    wr<uint32_t>(self, 0x6C, 0u);
    wr<uint32_t>(self, 0x70, 0u);
    h2::callThis<uint32_t>(0x005C2BE0, o + 0x44);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
