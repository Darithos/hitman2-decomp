// FUN_004a91a0 -- 0x004A91A0 -- vtable slot (data reference 0x0064D8A8): forwards to ZSoundSegmentVolume::GetValues (0x004A91B0) with the SECOND stack argument only; the first one is ignored.
//
//   uint32_t __thiscall FUN_004a91a0(void* this, uint32_t a1, uint32_t a2);   // RET 8; ECX passed on unchanged (the callee reads it first)
//
//   mov eax,[esp+8] ; push eax ; call 0x004A91B0 ; ret 8
//   return 0x004A91B0(this, a2);      // __thiscall, one stack argument (RET 4); EAX = its result in full
//
// Callee EAX: 0x004A91B0 writes EAX at its very beginning (`mov eax,[esi]`, esi = its stack argument) and its two exits are `mov al,1 ; ... ret 4` after EAX loads, so EAX is always fully
// written by the callee (bits 8..31 = whatever its body left there); a plain call result is therefore the original's EAX.
// Verified in the function lab (tests/lab/FUN_004a91a0.cpp), the callee mocked. Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_004a91a0(void* self, void* /*edx*/, uint32_t /*a1*/, uint32_t a2) {
    return h2::callThis<uint32_t>(0x004A91B0, self, a2);
}

} // namespace h2::impl
