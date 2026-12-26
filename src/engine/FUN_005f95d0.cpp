// FUN_005f95d0 -- 0x005F95D0 -- pop the first free entry of the handle pool and mark it allocated; returns its index.
//
//   uint32_t __thiscall FUN_005f95d0(void* this);    // plain RET, no stack argument (only caller 0x005F9610: `call` with ECX = pool, ECX survives the call); EAX = the index
//
//   idx = this[1];                                   // first free entry
//   this[1] = entry(idx).next & 0x7FFFFFFF;          // [this + idx*8 + 0xC]
//   this[0] += 1;
//   entry(idx).next = 0xFFFFFFFE;                    // [this + idx*8 + 0xC]  (written through EDX+4, after the read above)
//   return idx;
//
// EAX is written first (`mov eax,[ecx+4]`) and never changed: the whole index. EDX is scratch, ESI is saved.
// Verified in the function lab (tests/lab/FUN_005f95d0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005f95d0(void* self, void* /*edx*/) {
    const uint32_t idx = h2::rd<uint32_t>(self, 4);
    const uint32_t next = h2::rd<uint32_t>(self, static_cast<uintptr_t>(idx) * 8 + 0xC) & 0x7FFFFFFFu;
    h2::wr<uint32_t>(self, 4, next);
    h2::wr<uint32_t>(self, 0, h2::rd<uint32_t>(self, 0) + 1u);
    h2::wr<uint32_t>(self, static_cast<uintptr_t>(idx) * 8 + 0xC, 0xFFFFFFFEu);
    return idx;
}

} // namespace h2::impl
