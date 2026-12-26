// ZSoundVolumetricSource_ActivateVolume -- 0x004A51B0 -- vtable method (data ref 0x0064DF38): store the low byte of the argument at this+0xFA.
//
//   uint32_t __thiscall ZSoundVolumetricSource_ActivateVolume(void* this, uint32_t a);   // RET 4; only the low byte of a is read (`mov al,[esp+4]`)
//
//   [this+0xFA] = (uint8_t)a ;  return AL = (uint8_t)a ;
// EAX AT THE RET: only AL is written (`mov al,byte ptr [esp+4]`), so EAX = (caller's EAX & 0xFFFFFF00) | (uint8_t)a: `entryEax` (the hook stub passes the caller's EAX in EDX).
// Convention from the asm (ECX = this, one stack argument, RET 4); the only reference is the vtable slot.
// Verified in the function lab (tests/lab/ZSoundVolumetricSource_ActivateVolume.cpp; EaxThunk). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZSoundVolumetricSource_ActivateVolume(void* self, uint32_t entryEax, uint32_t a) {
    const uint8_t al = static_cast<uint8_t>(a);
    h2::wr<uint8_t>(self, 0xFA, al);
    return (entryEax & 0xFFFFFF00u) | al;
}

} // namespace h2::impl
