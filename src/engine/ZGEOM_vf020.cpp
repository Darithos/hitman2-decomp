// ZGEOM vtable slot 20 -- 0x0043BD10 -- find the entry with a given key in the chunk table hanging off this object.
// 
//   void* __thiscall ZGEOM_vf020(ZGEOM* this, uint32_t key);                 // RET 4; returns the entry address or null
// 
//   a = this->+0x10;  chunk = a->+0x0C;  (either null -> null)           flags = chunk->+0x04;  flags >= 0 (top bit clear) -> null
//   first entry = (flags & 0x40000000) ? chunk + chunk->+0x10 * 4 + 0x14 : chunk + 0x10        (32-bit wrap; address 0 -> null)
//   count = chunk->+0x0C (signed; <= 0 -> null);  each entry: key dword at +0, then a dword whose low 30 bits are the entry's size in bytes.
// Linear search by key; at most `count` entries are visited.
//
// Verified in the function lab (tests/lab/ZGEOM_vf020.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZGEOM_vf020(void* self, void* /*edx*/, uint32_t key) {
    void* a = rdp(self, 0x10);
    if (!a) return nullptr;
    void* chunk = rdp(a, 0x0C);
    if (!chunk) return nullptr;
    const int32_t flags = rd<int32_t>(chunk, 0x04);
    if (flags >= 0) return nullptr;
    const uint32_t chunkAddr = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(chunk));
    uint32_t entry = (flags & 0x40000000) ? chunkAddr + rd<uint32_t>(chunk, 0x10) * 4 + 0x14 : chunkAddr + 0x10;
    if (entry == 0) return nullptr;
    int32_t count = rd<int32_t>(chunk, 0x0C);
    if (count <= 0) return nullptr;
    do {
        void* e = reinterpret_cast<void*>(static_cast<uintptr_t>(entry));
        if (rd<uint32_t>(e, 0) == key) return e;
        entry += rd<uint32_t>(e, 4) & 0x3FFFFFFFu;
        --count;
    } while (count > 0);
    return nullptr;
}

} // namespace h2::impl
