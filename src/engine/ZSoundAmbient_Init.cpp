// ZSoundAmbient_Init -- 0x004AA6B0 -- vtable method (0x0064DAD8): forward the stream (the SECOND stack argument) to the real initializer 0x004AA6C0.
//
//   uint32_t __thiscall ZSoundAmbient_Init(void* this, uint32_t geom, uint32_t stream);   // RET 8; EAX = the result of 0x004AA6C0; `geom` (the first argument) is not used
//
//   mov eax,[esp+8] ; push eax ; call 0x004AA6C0 ; ret 8            ECX = this stays untouched across the call
//   return 0x004AA6C0(this, stream);                                  thiscall, one stack argument (RET 4)
// EAX AT THE RET: the callee's result (nothing is written after the call). Callee-EAX rule: 0x004AA6C0 (231 bytes, RET 4) ends `call [..+0xEC] ; pop edi ; mov [esi+0x7e],eax ; pop esi ; mov al,bl ; pop ebx ; ret 4`: bits 8..31 = the last virtual call's result, written inside the callee on every path (never the entry EAX).
// Only a vtable reference (no direct caller). The PS2 twin shows `Init(ZGEOM*, DBREAD&)` calling the same-shape reader.
// Verified in the function lab (tests/lab/ZSoundAmbient_Init.cpp), the callee mocked. Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZSoundAmbient_Init(void* self, void* /*edx*/, uint32_t /*geom*/, uint32_t stream) {
    return h2::callThis<uint32_t>(0x004AA6C0, self, stream);
}

} // namespace h2::impl
