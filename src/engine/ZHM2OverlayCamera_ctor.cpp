// ZHM2OverlayCamera constructor -- 0x004EF280 -- run the base constructor 0x0042FED0 with the same three arguments, then set the ZHM2OverlayCamera vtable and two fields.
//
//   ZHM2OverlayCamera* __thiscall ZHM2OverlayCamera_ctor(ZHM2OverlayCamera* this, uint32_t a1, uint32_t a2, uint32_t a3);   // RET 12; EAX = this (ALWAYS)
//
// 0x0042FED0(this, a1, a2, a3)        (__thiscall, RET 12; the arguments are passed through unchanged and in the same order; its result is ignored)
// this->0x00  = 0x00654578            (vtable of ZHM2OverlayCamera)
// this->0x192 = 0                     (dword, unaligned)
// this->0x196 = 0x42C80000            (100.0f, dword, unaligned)
// All stores come AFTER the base constructor call. EAX = this (`mov eax,esi`); the callee result does not reach EAX.
// Verified in the function lab (tests/lab/ZHM2OverlayCamera_ctor.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZHM2OverlayCamera_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x0042FED0, self, a1, a2, a3);
    wr<uint32_t>(self, 0x00, 0x00654578u);
    wr<uint32_t>(self, 0x192, 0u);
    wr<uint32_t>(self, 0x196, 0x42C80000u);
    return self;
}

} // namespace h2::impl
