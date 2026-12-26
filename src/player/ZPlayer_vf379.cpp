// ZPlayer vtable slot 379 -- 0x0045F5A0 -- register an entry in the pointer table at +0x9B9, indexed by entry->+0x10; keep the unsigned
// high-water mark at +0x9B5.
//
//   uint32_t __thiscall ZPlayer_vf379(ZPlayer* this, void* entry);           // RET 4; returns idx (EAX), callers use it
//
// idx = entry->+0x10 is read first, table[idx] = entry (no bounds check), then if (this->+0x9B5 < idx) this->+0x9B5 = idx (unsigned).
// EAX is left holding idx (the value read BEFORE the store, not re-read afterwards) on both paths.
//
// Verified in the function lab (tests/lab/ZPlayer_vf379.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZPlayer_vf379(void* self, void* /*edx*/, void* entry) {
    const uint32_t idx = rd<uint32_t>(entry, 0x10);
    wr<uint32_t>(self, 0x9B9 + idx * 4, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(entry)));
    if (rd<uint32_t>(self, 0x9B5) < idx) wr<uint32_t>(self, 0x9B5, idx);
    return idx;
}

} // namespace h2::impl
