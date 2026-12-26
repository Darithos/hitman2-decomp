// ZWINGROUP vtable slot 126 -- 0x004BB920 -- debug dump of a window group (the "indent" is passed to 0x005B30B0, which turns it into a string of that many spaces),
// then the same dump (indent + 4) of every child window.
//
//   uint32_t __thiscall ZWINGROUP_vf126(ZWINGROUP* this, uint32_t indent, uint32_t unused);          // RET 8: two stack arguments, only the first is read
//
// p = this->0x54;  r = 0x4347F0(p);  while (r) { p = 0x5BB070(p);  r = 0x4347F0(p); }                 // __thiscall, ECX = p; RET 0 (both); only the loop of calls matters here
// if (this->0x30 & 0x800) 0x5B30B0(indent);                                                         // __thiscall, ECX = indent, RET 0: returns a pointer to a static pad buffer
// if (this->0x30 & 0x02)  0x5B30B0(indent);                                                         // the flags are re-read from memory after the first call
// 0x5B30B0(indent);  0x5B30B0(indent);  0x5B30B0(indent);
// for (n = this->0x50; n; n = n->0x60)  if (n->0x54) n->0x54.vf126(indent + 4, 0);                  // vtable slot 126 (0x1F8), result ignored; n->0x60 is re-read after the call
// return 0x5B30B0(indent + 4 - 4);                                                                  // EAX = the result of this LAST call (0x5B30B0 always writes EAX), NOT void
//
// Notes: 0x4347F0 / 0x5BB070 / 0x5B30B0 all write EAX on every path (read in the disassembly), so no entry-EAX preloading is needed. The `mov eax,[this+0x30]` at 0x4BB967 and
// the `lea esp,[esp]` at 0x4BB989 are dead / alignment. Verified in the function lab (tests/lab/ZWINGROUP_vf126.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZWINGROUP_vf126(void* self, void* /*edx*/, uint32_t indent, uint32_t /*unused*/) {
    const void* const pad = reinterpret_cast<const void*>(static_cast<uintptr_t>(indent));       // ECX of every 0x5B30B0 call is the integer itself
    const void* p = rdp(self, 0x54);
    uint32_t r = h2::callThis<uint32_t>(0x004347F0, p);
    while (r != 0) {
        p = h2::callThis<const void*>(0x005BB070, p);
        r = h2::callThis<uint32_t>(0x004347F0, p);
    }
    if ((rd<uint32_t>(self, 0x30) & 0x800u) != 0) h2::callThis<uint32_t>(0x005B30B0, pad);
    if ((rd<uint8_t>(self, 0x30) & 0x02u) != 0) h2::callThis<uint32_t>(0x005B30B0, pad);
    h2::callThis<uint32_t>(0x005B30B0, pad);
    h2::callThis<uint32_t>(0x005B30B0, pad);
    h2::callThis<uint32_t>(0x005B30B0, pad);
    const uint32_t inner = indent + 4u;
    for (void* n = rdp(self, 0x50); n != nullptr; n = rdp(n, 0x60)) {
        void* const child = rdp(n, 0x54);
        if (child != nullptr) h2::vcall<void>(child, 126, inner, 0u);
    }
    return h2::callThis<uint32_t>(0x005B30B0, reinterpret_cast<const void*>(static_cast<uintptr_t>(inner - 4u)));
}

} // namespace h2::impl
