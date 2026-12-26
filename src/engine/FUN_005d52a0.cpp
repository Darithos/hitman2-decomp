// FUN_005d52a0 -- 0x005D52A0 -- (scriptdll) after 0x005D7A30 on the sub-object, clamp the counter [[this+0xc]+0x98] down to a limit.
//
//   uint32_t __thiscall FUN_005d52a0(void* this);   // plain RET, no stack args, ECX = this
//   0x005D7A30(ECX = [[this+0xc]+4]);               // __thiscall, RET 0, result dead
//   limit = 0;
//   if (0x005B2B40(ECX = [this+0xc]+0x14))          // __thiscall, RET 0, only tested for non-zero
//       limit = vcall(this, slot 0x84/4 = 33, [this+0xc]+0x14);   // call [[this]+0x84], one stack arg (the callee pops it); receiver = ESI = this
//   while ([[this+0xc]+0x98] > limit (unsigned)) [[this+0xc]+0x98] -= 1;    // re-reads [this+0xc] and the counter every round
//   [[this+0xc]+0x98] = limit;
//   return [this+0xc] + 0x98;                       // EAX = the address of the counter (last reload)
//
// Verified in the function lab (tests/lab/FUN_005d52a0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005d52a0(void* self, void* /*edx*/) {
    h2::callThis<uint32_t>(0x005D7A30, h2::rdp(h2::rdp(self, 0xc), 4));
    uint32_t limit = 0;
    if (h2::callThis<uint32_t>(0x005B2B40, (void*)((uint8_t*)h2::rdp(self, 0xc) + 0x14))) {
        limit = h2::vcall<uint32_t>(self, 0x84 / 4, (uint32_t)(uintptr_t)((uint8_t*)h2::rdp(self, 0xc) + 0x14));
    }
    uint8_t* p = (uint8_t*)h2::rdp(self, 0xc) + 0x98;
    uint32_t cur = h2::rd<uint32_t>(h2::rdp(self, 0xc), 0x98);
    if (cur > limit) {
        do {
            --cur;
            h2::wr<uint32_t>(p, 0, cur);
            p = (uint8_t*)h2::rdp(self, 0xc) + 0x98;
            cur = h2::rd<uint32_t>(h2::rdp(self, 0xc), 0x98);
        } while (cur > limit);
    }
    h2::wr<uint32_t>(p, 0, limit);
    return (uint32_t)(uintptr_t)p;
}

} // namespace h2::impl
