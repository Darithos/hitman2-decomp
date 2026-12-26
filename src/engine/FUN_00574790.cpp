// FUN_00574790 -- 0x00574790 -- tracklnk_hm2_if.cpp: copy constructor of a vector of dwords {+0 begin, +4 end, +8 capacity end}: clears the three fields of `this`, allocates
// (end - begin) / 4 dwords with 0x005C9380 (__thiscall on `this`, ONE stack argument = the byte count, RET 4) unless the source is empty, then copies the source range into the block.
//
//   uint32_t __thiscall FUN_00574790(void* this, void* src);        // RET 4; no direct caller needed to know: ECX = this is read (`mov esi,ecx`)
//
//   n = (src->end - src->begin) >> 2 (arithmetic shift, read BEFORE the fields of this are cleared: `this` may alias `src`);
//   this->begin = this->end = this->cap = 0;
//   p = (n == 0) ? 0 : alloc(this, n * 4);
//   this->begin = p; this->end = p; this->cap = p + n * 4;
//   b = src->begin; e = src->end;                    // RE-READ after the allocation and the three stores
//   while (b != e) { if (p) *p = *b; ++b; ++p; }     // JNZ loop: terminates on equality exactly like the original
//   this->end = p;
//   return this;                                     // EAX = ESI = this
//
// Convention from the asm: ECX = this (read first), one stack argument, `RET 4`. EAX is `mov eax,esi` on the only path. The allocator 0x005C9380 is called through h2::callThis (ECX = this as in the
// original; the callee does not read it, mock rule (b) logs it anyway). No global. No virtual call. Size 111.
// Verified in the function lab (tests/lab/FUN_00574790.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00574790(void* self, void* /*edx*/, void* src) {
    const uint32_t b0 = h2::rd<uint32_t>(src, 0);
    const int32_t n = static_cast<int32_t>(h2::rd<uint32_t>(src, 4) - b0) >> 2;
    h2::wr<uint32_t>(self, 0, 0);
    h2::wr<uint32_t>(self, 4, 0);
    h2::wr<uint32_t>(self, 8, 0);
    uint32_t p;
    if (n == 0) {
        p = 0;
    } else {
        p = h2::callThis<uint32_t>(0x005C9380, self, static_cast<uint32_t>(n) * 4u);
    }
    h2::wr<uint32_t>(self, 0, p);
    h2::wr<uint32_t>(self, 4, p);
    h2::wr<uint32_t>(self, 8, p + static_cast<uint32_t>(n) * 4u);
    const uint32_t e = h2::rd<uint32_t>(src, 4);
    uint32_t b = h2::rd<uint32_t>(src, 0);
    if (b != e) {
        do {
            if (p != 0) h2::wr<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(p)), 0, h2::rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(b)), 0));
            b += 4;
            p += 4;
        } while (b != e);
    }
    h2::wr<uint32_t>(self, 4, p);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
