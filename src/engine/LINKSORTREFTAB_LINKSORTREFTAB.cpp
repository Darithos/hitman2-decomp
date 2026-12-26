// LINKSORTREFTAB_LINKSORTREFTAB -- 0x005AF5A0 -- constructor of LINKSORTREFTAB (reftab.cpp, vtable 0x0065F098): sets up the table geometry from (count, size).
//
//   void* __thiscall LINKSORTREFTAB_LINKSORTREFTAB(void* this, int32_t count, int32_t size);   // RET 8; EAX = this
//
//   if (count < 1) count = 1;                  // signed `jge`
//   stride = size + 4;                         // entry size in dwords: payload + 4
//   [this+0x10] = stride * count;              // 32-bit imul, wraps
//   [this+0x14] = [this+0x04] = [this+0x08] = [this+0x24] = [this+0x1C] = [this+0x20] = [this+0x28] = 0;
//   [this+0x18] = stride;  [this+0x0C] = count;
//   [this+0x00] = 0x0065F098;                  // vtable (the original first stores base vtable 0x0063B530, overwritten; the +0x28 store comes after it)
//   return this;
//
// Convention from the asm: `mov edx,[esp+4]` ... `mov eax,ecx` (ECX = this, not read before), two stack arguments, `ret 8`; EAX = this on the single path.
// Verified in the function lab (tests/lab/LINKSORTREFTAB_LINKSORTREFTAB.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall LINKSORTREFTAB_LINKSORTREFTAB(void* self, void* /*edx*/, int32_t count, int32_t size) {
    h2::wr<uint32_t>(self, 0x00, 0x0063B530u);
    if (count < 1) count = 1;
    const int32_t stride = size + 4;
    h2::wr<int32_t>(self, 0x10, static_cast<int32_t>(static_cast<uint32_t>(stride) * static_cast<uint32_t>(count)));
    h2::wr<int32_t>(self, 0x18, stride);
    h2::wr<uint32_t>(self, 0x14, 0u);
    h2::wr<int32_t>(self, 0x0C, count);
    h2::wr<uint32_t>(self, 0x04, 0u);
    h2::wr<uint32_t>(self, 0x08, 0u);
    h2::wr<uint32_t>(self, 0x24, 0u);
    h2::wr<uint32_t>(self, 0x1C, 0u);
    h2::wr<uint32_t>(self, 0x20, 0u);
    h2::wr<uint32_t>(self, 0x00, 0x0065F098u);
    h2::wr<uint32_t>(self, 0x28, 0u);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
