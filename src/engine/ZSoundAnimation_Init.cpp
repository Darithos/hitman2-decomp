// ZSoundAnimation_Init -- 0x004A7200 -- vtable method (0x0064D708 (slot 32 of vtable 0x0064D688)): forward the stream (the SECOND stack argument) to the real initializer 0x004A7210.
//
//   uint32_t __thiscall ZSoundAnimation_Init(void* this, uint32_t geom, uint32_t stream);   // RET 8; EAX = the result of 0x004A7210; `geom` (the first argument) is not used
//
//   mov eax,[esp+8] ; push eax ; call 0x004A7210 ; ret 8            ECX = this stays untouched across the call
//   return 0x004A7210(this, stream);                                  thiscall, one stack argument (RET 4)
// EAX AT THE RET: the callee's result (nothing is written after the call). Callee-EAX rule: 0x004A7210 (511 bytes, RET 4) starts with `call 0x005C1630` and ends `fnstsw ax ; mov al,1`: bits 8..31 come from the last virtual call's result inside the callee, never from the entry EAX.
// Only a vtable reference (no direct caller). The PS2 twin shows `Init(ZGEOM*, DBREAD&)` calling the same-shape reader.
// Verified in the function lab (tests/lab/ZSoundAnimation_Init.cpp), the callee mocked. Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZSoundAnimation_Init(void* self, void* /*edx*/, uint32_t /*geom*/, uint32_t stream) {
    return h2::callThis<uint32_t>(0x004A7210, self, stream);
}

} // namespace h2::impl
