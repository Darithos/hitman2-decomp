// ZItemContainer::vf196 -- 0x004799D0 -- clear bit 6 (0x40) of the dword at this+0x08 and return true in AL.
//
//   uint32_t __thiscall ZItemContainer_vf196(ZItemContainer* this, uint32_t /*unused*/);   // RET 4 (one stack argument, popped, never read)
//
// this->0x08 &= 0xFFFFFFBF;  return AL = 1.
// EAX AT THE RET: the original is `and [ecx+8],0xFFFFFFBF ; mov al,1 ; ret 4`: only AL is written, so EAX = (caller's EAX & 0xFFFFFF00) | 1. `entryEax` is the caller's
// EAX (the hook stub copies it into EDX for functions whose 2nd parameter is named entryEax).
// Verified in the function lab (tests/lab/ZItemContainer_vf196.cpp), full 32-bit EAX and the stack pop compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZItemContainer_vf196(void* self, uint32_t entryEax, uint32_t /*unusedStackArg*/) {
    h2::wr<uint32_t>(self, 0x08, h2::rd<uint32_t>(self, 0x08) & 0xFFFFFFBFu);
    return (entryEax & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
