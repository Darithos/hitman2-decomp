// CWeaponAmmo_Active -- 0x00560EB0 -- byte getter (weaponammo.cpp; referenced only from a vtable slot, 0x0065D330): read the byte at this+0x11D and return it as a bool.
//
//   uint32_t __thiscall CWeaponAmmo_Active(void* this);     // plain RET, no stack argument; EAX = the CALLER's EAX with only AL replaced (see below)
//
//   AL = (byte != 0): `mov al,[ecx+0x11D] ; test al,al ; setnz al ; ret`
//
// EAX AT THE RET: the only write is to AL, so bits 8..31 are the caller's EAX on entry: `entryEax` (the hook stub copies the caller's EAX into EDX for the functions whose second
// parameter is named `entryEax`). The convention is read from the asm: ECX is read first and nothing else is read.
// Verified in the function lab (tests/lab/CWeaponAmmo_Active.cpp), full EAX compared through lab::EaxThunk. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall CWeaponAmmo_Active(void* self, uint32_t entryEax) {
    const uint32_t al = (h2::rd<uint8_t>(self, 0x11D) != 0u) ? 1u : 0u;
    return (entryEax & 0xFFFFFF00u) | al;
}

} // namespace h2::impl
