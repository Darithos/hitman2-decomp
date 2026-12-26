// ZRelayMessageList_Init -- 0x004A1740 -- vtable method (0x0064D1B8): forward the stream (the SECOND stack argument) to the real initializer 0x004A16B0.
//
//   uint32_t __thiscall ZRelayMessageList_Init(void* this, uint32_t geom, uint32_t stream);   // RET 8; EAX = the result of 0x004A16B0; `geom` (the first argument) is not used
//
//   mov eax,[esp+8] ; push eax ; call 0x004A16B0 ; ret 8            ECX = this stays untouched across the call
//   return 0x004A16B0(this, stream);                                  thiscall, one stack argument (RET 4)
// EAX AT THE RET: the callee's result (nothing is written after the call). Callee-EAX rule: 0x004A16B0 (130 bytes, RET 4) starts with `call 0x005C1530` and every exit follows a call result or `test eax,eax`, so its EAX never depends on the EAX it was entered with.
// Only a vtable reference (no direct caller). The PS2 twin shows `Init(ZGEOM*, DBREAD&)` calling the same-shape reader.
// Verified in the function lab (tests/lab/ZRelayMessageList_Init.cpp), the callee mocked. Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZRelayMessageList_Init(void* self, void* /*edx*/, uint32_t /*geom*/, uint32_t stream) {
    return h2::callThis<uint32_t>(0x004A16B0, self, stream);
}

} // namespace h2::impl
