// ZLIST vtable slot 0 -- 0x004454C0 -- reset the object this->0x08 points at: set three of its fields to zero through its setters.
//
//   uint32_t __thiscall ZLIST_vf000(ZLIST* this);        // plain RET; EAX = the result of the LAST call (0x005BBCC0), callers may read it
//
// Every call uses ECX = this->0x08, read from memory again before each call:
//   0x005BBCE0(0, 0, 0)         thiscall, 3 stack args (RET 12)
//   0x005BA9B0(&v)              thiscall, 1 stack arg (RET 4); v is a 12-byte stack vector { 0, 0, 0 } (three 4-byte values, the original reserves exactly 0xC bytes)
//   0x005BBCC0(0)               thiscall, 1 stack arg (RET 4)         <- its result stays in EAX
// The vector is zeroed AFTER the first call and before the second one (the callee reads all 12 bytes).
// Verified in the function lab (tests/lab/ZLIST_vf000.cpp): full EAX compared, the mocks rewrite this->0x08 to prove the re-reads. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLIST_vf000(void* self, void* /*edx*/) {
    h2::callThis<uint32_t>(0x005BBCE0, h2::rdp(self, 0x08), 0u, 0u, 0u);
    uint32_t v[3] = {0u, 0u, 0u};        // the original's 0xC-byte local at [entry esp - 0xC]
    h2::callThis<uint32_t>(0x005BA9B0, h2::rdp(self, 0x08), static_cast<uint32_t*>(v));
    return h2::callThis<uint32_t>(0x005BBCC0, h2::rdp(self, 0x08), 0u);
}

} // namespace h2::impl
