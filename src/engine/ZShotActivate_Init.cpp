// ZShotActivate_Init -- 0x004B7920 -- vtable method (0x0064EE58 (slot 32 of vtable 0x0064EDD8)): forward the stream (the SECOND stack argument) to the real initializer 0x004B7930.
//
//   uint32_t __thiscall ZShotActivate_Init(void* this, uint32_t geom, uint32_t stream);   // RET 8; EAX = the result of 0x004B7930; `geom` (the first argument) is not used
//
//   mov eax,[esp+8] ; push eax ; call 0x004B7930 ; ret 8            ECX = this stays untouched across the call
//   return 0x004B7930(this, stream);                                  thiscall, one stack argument (RET 4)
// EAX AT THE RET: the callee's result (nothing is written after the call). Callee-EAX rule: 0x004B7930 (373 bytes, RET 4, SEH frame) ends with `call 0x005AE5C0`, which starts with `mov eax,fs:[0]`: EAX is written inside the callee on every path.
// Only a vtable reference (no direct caller). The PS2 twin shows `Init(ZGEOM*, DBREAD&)` calling the same-shape reader.
// Verified in the function lab (tests/lab/ZShotActivate_Init.cpp), the callee mocked. Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZShotActivate_Init(void* self, void* /*edx*/, uint32_t /*geom*/, uint32_t stream) {
    return h2::callThis<uint32_t>(0x004B7930, self, stream);
}

} // namespace h2::impl
