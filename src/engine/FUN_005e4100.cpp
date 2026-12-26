// FUN_005e4100 -- 0x005E4100 -- free the block owned by the vector embedded at this+0xC (begin at +0xC, end at +0x14): free(begin, end - begin) when both are non-zero.
//
//   uint32_t __thiscall FUN_005e4100(void* this);        // plain RET, no stack argument (caller FUN_005E40B0 0x005E40E4)
//
//   p = *(uint32_t*)(this + 0xC);  size = *(uint32_t*)(this + 0x14) - p;
//   if (p == 0 || size == 0) return size;               // EAX = [this+0x14] - p (when p == 0 that is [this+0x14]; when the size is 0 it is 0): `sub eax,edx` is the last write
//   return 0x005C93B0(p, size);                         // __thiscall-looking (`add ecx,0xC` = this+0xC is the receiver; the callee ignores ECX), two stack arguments (RET 8); EAX = its result
// 0x005C93B0 writes EAX as its first instruction, so a plain call returns exactly what the original leaves.
// Verified in the function lab (tests/lab/FUN_005e4100.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005e4100(void* self, void* /*edx*/) {
    const uint32_t p = h2::rd<uint32_t>(self, 0xC);
    const uint32_t size = h2::rd<uint32_t>(self, 0x14) - p;
    if (p == 0u || size == 0u) return size;
    return h2::callThis<uint32_t>(0x005C93B0, static_cast<const uint8_t*>(self) + 0xC, p, size);
}

} // namespace h2::impl
