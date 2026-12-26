// FUN_005261b0 -- 0x005261B0 -- a tiny method of a ZHitmanAction subclass (vtable slot, data xref 0x0065939C): clear two flag bytes of the hitman object at this+0xC.
//
//   uint32_t __thiscall FUN_005261b0(void* this);   // plain RET, no stack argument; EAX = (entry EAX & 0xFFFFFF00): `xor al,al` is the only write to EAX (the stores use AL)
//
//   hm = this[+0xC];   hm[+0x11E0] = 0;                // `mov edx,[ecx+0xc] ; xor al,al ; mov [edx+0x11e0],al`
//   hm = this[+0xC];   hm[+0x1174] = 0;                // the hitman pointer is re-read (`mov ecx,[ecx+0xc]`)
//   return entryEax & 0xFFFFFF00;
//
// EAX: only AL is written, so the caller's EAX comes back in bits 8..31: `entryEax` (the hook stub copies the caller's EAX into EDX). No direct caller (vtable slot only): the convention comes from
// the asm (ECX read first, no stack access, plain RET).
// Verified in the function lab (tests/lab/FUN_005261b0.cpp): the original is entered through lab::EaxThunk with a random EAX. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005261b0(void* self, uint32_t entryEax) {
    h2::wr<uint8_t>(h2::rdp(self, 0x0C), 0x11E0, 0);
    h2::wr<uint8_t>(h2::rdp(self, 0x0C), 0x1174, 0);
    return entryEax & 0xFFFFFF00u;
}

} // namespace h2::impl
