// FUN_005e8590 -- 0x005E8590 -- SDL engine: total length of a chain of segments: sum of 0x005E7A90(node+0x58) over this and every node reached through +0x98.
//
//   uint32_t __thiscall FUN_005e8590(void* this);       // plain RET, no stack argument (callers 0x005E8555 and itself at 0x005E85A7)
//
// The original is recursive (`len = f(this+0x58) ; next = [this+0x98] ; if (next) len += this->f(next)`); this version is the equivalent loop: the same calls of 0x005E7A90 in the same
// order with the same receivers, [node+0x98] read AFTER each length call, and the same 32-bit sum. EAX at the RET = the sum, all of EAX (`mov eax,esi`).
// Verified in the function lab (tests/lab/FUN_005e8590.cpp; the original's recursion runs for real there, the 0x005E7A90 call site is mocked). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005e8590(void* self, void* /*edx*/) {
    uint32_t sum = 0;
    const void* node = self;
    for (;;) {
        sum += h2::callThis<uint32_t>(0x005E7A90, static_cast<const uint8_t*>(node) + 0x58);
        node = h2::rdp(node, 0x98);
        if (!node) break;
    }
    return sum;
}

} // namespace h2::impl
