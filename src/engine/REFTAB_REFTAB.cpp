// REFTAB::REFTAB -- 0x005ADE50 -- constructor of the reference table: store the vtable and the sizing fields from (nElements, extra words per element).
//
//   void* __thiscall REFTAB_REFTAB(void* this, int32_t nElements, int32_t extra);       // RET 8 (direct callers push `push 0 ; push 2`, `push 1 ; push 0x20` ... then `mov ecx,...`); EAX = this
//
//   n = nElements;  if (n < 1) n = 1;                  // SIGNED compare (`cmp edx,1 ; jge`)
//   eleSize = extra + 1;                               // `inc ecx` on the second argument
//   [this+0x00] = 0x0063B530;                          // the vtable
//   [this+0x10] = eleSize * n;                         // 32-bit imul
//   [this+0x14] = 0;  [this+0x04] = 0;  [this+0x08] = 0;
//   [this+0x18] = eleSize;  [this+0x0C] = n;
//   return this;                                       // `mov eax,ecx` at the very top, EAX = this at the RET (all of EAX)
//
// The stores happen in the order above (the object is not aliased by the arguments, which are plain values). ESI is saved/restored by the original (push/pop) and does not escape.
// Verified in the function lab (tests/lab/REFTAB_REFTAB.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

void* __fastcall REFTAB_REFTAB(void* self, void* /*edx*/, int32_t nElements, int32_t extra) {
    int32_t n = nElements;
    if (n < 1) n = 1;
    const int32_t eleSize = extra + 1;
    h2::wr<uint32_t>(self, 0x00, 0x0063B530u);
    h2::wr<uint32_t>(self, 0x10, static_cast<uint32_t>(eleSize) * static_cast<uint32_t>(n));
    h2::wr<uint32_t>(self, 0x14, 0u);
    h2::wr<uint32_t>(self, 0x04, 0u);
    h2::wr<uint32_t>(self, 0x08, 0u);
    h2::wr<uint32_t>(self, 0x18, static_cast<uint32_t>(eleSize));
    h2::wr<uint32_t>(self, 0x0C, static_cast<uint32_t>(n));
    return self;
}

} // namespace h2::impl
