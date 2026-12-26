// ZPrimControlBase_AllocSprites -- 0x00614A60 -- allocate `n` bytes from the sprite pool allocator at this+8 and return the address inside this object, or 0 on failure.
//
//   uint32_t __thiscall ZPrimControlBase_AllocSprites(ZPrimControlBase* this, uint32_t n);      // RET 4; EAX = this + off + 0xC, or 0
//
//   off = 0x005B07F0(ECX = [this+8], n, 1);        // ZOffsetAlloc::Alloc(size, align?-flag): __thiscall, RET 8, writes all of EAX on every path (or eax,-1 / mov eax,[..])
//   if (off == -1) return 0;                       // `xor eax,eax`
//   return off + this + 0xC;                       // `lea eax,[eax+esi+0xc]`
//
// Callee arity: 0x005B07F0 ends in RET 8 on both of its returns (read in its asm); the two pushes (1, n) both belong to it. PS2 twin: AllocSprites(this, param) = ZOffsetAlloc::Alloc(this[8], param, true).
// Verified in the function lab (tests/lab/ZPrimControlBase_AllocSprites.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZPrimControlBase_AllocSprites(void* self, void* /*edx*/, uint32_t n) {
    const uint32_t off = h2::callThis<uint32_t>(0x005B07F0, h2::rdp(self, 0x8), n, 1u);
    if (off == 0xFFFFFFFFu) return 0u;
    return off + static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)) + 0xCu;
}

} // namespace h2::impl
