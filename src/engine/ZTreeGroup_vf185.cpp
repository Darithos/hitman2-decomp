// ZTreeGroup vtable slot 185 -- 0x004567B0 -- set the "active" flag (byte at +0x75): on a change, (de)register this group with the owner's registry (0x005BDA60) and its children.
//
//   uint32_t __thiscall ZTreeGroup_vf185(ZTreeGroup* this, uint8_t flag);                  // RET 4; EAX = see below; second parameter is the caller's entry EAX
//
// al = (uint8_t)flag;  if (this->+0x75 == al) return (entryEax & 0xFFFFFF00) | al;          // only AL is written on this path: bits 8..31 are the caller's
// if (al != 0) { this->+0x75 = 1;                                                           //   flag set FIRST
//     if ((uint8_t)this.vf189() != 0) return <vf189 EAX>;
//     if (this.vf9() == 0) return 0;  B = callThis(0x005BDA60, this.vf9()->+8);  if (B == 0) return 0;
//     callThis(0x00455A10, B, this);   then for each child[i] of the list at this->+0x7B (re-read after every call): callThis(0x00455B00, B, child[i]) }
// else { this.vf197();  this->+0x75 = 0;                                                    //   flag cleared AFTER vf197
//     (same checks with vf189 / vf9 / 0x005BDA60);  callThis(0x00455B00, B, this);  for each child[i]: callThis(0x00455A10, B, child[i]) }
// EAX at the RET (never set explicitly): vf189 result when its AL != 0; 0 when vf9 / B / the list pointer is null; the list pointer when the count is 0;
// after a loop the last re-read of this->+0x7B (the list pointer). Compared in full in the lab.
// Verified in the function lab (tests/lab/ZTreeGroup_vf185.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

static inline void* asPtr(uint32_t v) { return reinterpret_cast<void*>(static_cast<uintptr_t>(v)); }

uint32_t __fastcall ZTreeGroup_vf185(void* self, uint32_t entryEax, uint32_t flag) {
    const uint8_t al = static_cast<uint8_t>(flag);
    if (rd<uint8_t>(self, 0x75) == al) return (entryEax & 0xFFFFFF00u) | al;
    // shared prefix/suffix of both branches: `first` = the call made on B with `this`, `second` = the call made on every child
    const uintptr_t first  = al != 0 ? 0x00455A10 : 0x00455B00;
    const uintptr_t second = al != 0 ? 0x00455B00 : 0x00455A10;
    if (al != 0) {
        wr<uint8_t>(self, 0x75, 1);
    } else {
        h2::vcall<uint32_t>(self, 197);
        wr<uint8_t>(self, 0x75, 0);
    }
    uint32_t eax = h2::vcall<uint32_t>(self, 189);
    if (static_cast<uint8_t>(eax) != 0) return eax;
    eax = h2::vcall<uint32_t>(self, 9);
    if (eax == 0) return 0;
    eax = h2::vcall<uint32_t>(self, 9);
    const uint32_t b = h2::callThis<uint32_t>(0x005BDA60, rdp(asPtr(eax), 8));
    if (b == 0) return 0;
    void* const bp = asPtr(b);
    h2::callThis<uint32_t>(first, bp, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)));
    eax = rd<uint32_t>(self, 0x7B);
    if (eax == 0) return 0;
    if (rd<uint16_t>(asPtr(eax), 0) == 0) return eax;
    uint32_t i = 0;
    uint32_t count;
    do {
        const uint32_t elem = rd<uint32_t>(asPtr(eax), 4 + i * 4);
        h2::callThis<uint32_t>(second, bp, elem);
        eax = rd<uint32_t>(self, 0x7B);                                     // re-read after the call
        count = rd<uint16_t>(asPtr(eax), 0);
        ++i;
    } while (i != count);
    return eax;
}

} // namespace h2::impl
