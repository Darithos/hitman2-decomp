// ZAnimSequence::Init -- 0x004B2170 -- vtable slot 66 (vtable 0x0064E860): read the object from the stream (0x004B20E0), then start the sequence (0x004B25C0).
//
//   uint32_t __thiscall ZAnimSequence_Init(ZAnimSequence* this, uint32_t geom, uint32_t stream);   // RET 8; EAX = the result of the LAST call (0x004B25C0); `geom` is not used
//
//   0x004B20E0(this, stream);     // thiscall, one stack argument (RET 4); `mov eax,[esp+8]` = the SECOND argument; its result is discarded
//   return 0x004B25C0(this);      // thiscall, no stack argument; `mov ecx,esi` re-loads this; its result stays in EAX at the RET (`pop esi` does not touch EAX)
// 0x004B25C0 is a bare `jmp 0x004B2530` (the sequence-start routine: ECX is read there, plain RET). 0x004B2530 ends in a call of 0x005AE5C0, which starts with `mov eax,fs:[0]`: EAX is
// ALWAYS written inside the callee (its result never depends on the EAX it was entered with), so a plain call is the faithful reading (callee-EAX rule checked in the asm of 0x004B2530,
// 0x005AE5C0). Only a vtable reference (no direct caller).
// Verified in the function lab (tests/lab/ZAnimSequence_Init.cpp), both callees mocked. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZAnimSequence_Init(void* self, void* /*edx*/, uint32_t /*geom*/, uint32_t stream) {
    h2::callThis<uint32_t>(0x004B20E0, self, stream);
    return h2::callThis<uint32_t>(0x004B25C0, self);
}

} // namespace h2::impl
