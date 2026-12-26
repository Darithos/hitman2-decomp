// ZRANGEHALFINGLIST_Save -- 0x004A0C80 -- (rangenotify.cpp; vtable-only, Save slot, called by FUN-level ZRangeNotify code at 004A0321 / 004A0338) write the half-range list to a save stream:
// four header dwords, then every node of the linked list (three dwords per node), then the end marker -1.
//
//   uint32_t __thiscall ZRANGEHALFINGLIST_Save(void* this, void* stream);   // RET 4; EAX = (result of the last 0x0042BDC0 call & 0xFFFFFF00) | 1 (the original ends `mov al,1`, bool-style)
//
//   I(v) = 0x0042BDC0(stream, v)                  // ZSaveGame::operator<<(int): __thiscall, ONE stack arg = the value, RET 4, returns the stream in EAX (`mov eax,esi`, all 32 bits)
//   I([this+0]); I([this+4]); I([this+8]); I([this+0xC]);
//   for (n = [this+0x14]; n != 0; n = [n+0x10]) { I([n]); I([n+4]); I([n+8]); }         // each value is read right before its own call, the next pointer after the third call
//   I(0xFFFFFFFF);
//   return (eax & 0xFFFFFF00) | 1;                // eax = the result of that last call
//
// The operator returns the stream pointer in all of EAX (read from its asm), so a plain call result is exact; the upper 24 bits of our return are that result's. Returned as uint32_t (not bool).
// The original has a 6-byte alignment filler `lea ebx,[ebx]` at 004A0CBA inside the size (executed when the list is not empty); the C++ does not reproduce it.
// Verified in the function lab (tests/lab/ZRANGEHALFINGLIST_Save.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZRANGEHALFINGLIST_Save(void* self, void* /*edx*/, void* stream) {
    auto I = [&](uint32_t v) { return h2::callThis<uint32_t>(0x0042BDC0, stream, v); };
    I(h2::rd<uint32_t>(self, 0x00));
    I(h2::rd<uint32_t>(self, 0x04));
    I(h2::rd<uint32_t>(self, 0x08));
    I(h2::rd<uint32_t>(self, 0x0C));
    void* node = h2::rdp(self, 0x14);
    while (node != nullptr) {
        I(h2::rd<uint32_t>(node, 0));
        I(h2::rd<uint32_t>(node, 4));
        I(h2::rd<uint32_t>(node, 8));
        node = h2::rdp(node, 0x10);
    }
    const uint32_t r = I(0xFFFFFFFFu);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
