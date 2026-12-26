// ZTARGET_GetPos -- 0x0046FDA0 -- (caller 0x004816C5 in GetRHandFireTarget: `lea ecx,[edi+0x293] ; call`, then `test al,al`) copy the three-float position stored at this+0x25 into the
// caller's buffer unless it is the "no position" marker (first dword == 0x7FFFFFFF). Returns AL = 1 when copied, AL = 0 when not.
//
//   uint32_t __thiscall ZTARGET_GetPos(void* this, void* out);       // RET 4; EAX: see below (only AL is written)
//
//   if (*(uint32_t*)(this+0x25) == 0x7FFFFFFF) return 0;            // `cmp dword [ecx+0x25],0x7FFFFFFF ; jnz ; xor al,al ; ret 4`
//   out[0] = [this+0x25]; out[1] = [this+0x29]; out[2] = [this+0x2D];   // raw dword copies at odd offsets (the first one is read a SECOND time, after the compare)
//   return 1;
//
// EAX AT THE RET: only AL is written on both paths (`xor al,al` / `mov al,1`). Path "no position": EAX = (caller's EAX & 0xFFFFFF00) = entryEax with AL cleared. Path "copied": `mov eax,[esp+4]`
// loaded the OUT POINTER into EAX before the copy, so EAX = (out & 0xFFFFFF00) | 1. `entryEax` (the hook stub passes the caller's EAX in EDX) is the second parameter.
// Verified in the function lab (tests/lab/ZTARGET_GetPos.cpp; EaxThunk), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZTARGET_GetPos(void* self, uint32_t entryEax, void* out) {
    if (h2::rd<uint32_t>(self, 0x25) == 0x7FFFFFFFu) return entryEax & 0xFFFFFF00u;
    const uint32_t x = h2::rd<uint32_t>(self, 0x25);
    h2::wr<uint32_t>(out, 0, x);
    const uint32_t y = h2::rd<uint32_t>(self, 0x29);
    h2::wr<uint32_t>(out, 4, y);
    const uint32_t z = h2::rd<uint32_t>(self, 0x2D);
    h2::wr<uint32_t>(out, 8, z);
    return (static_cast<uint32_t>(reinterpret_cast<uintptr_t>(out)) & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
