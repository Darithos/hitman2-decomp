// FUN_005ed050 -- 0x005ED050 -- vtable method (slot 37 of the sound classes with vtables 0x00661730 ...): address of an entry inside the buffer pointed to by this+0xA269.
//
//   uint32_t __thiscall FUN_005ed050(void* this, uint32_t offset);      // RET 4; EAX = base + offset, or 0 (all of EAX on every path)
//
//   base = [this+0xA269];
//   if (base == 0) return 0;            // `jnz` not taken: EAX is the loaded base, which is 0
//   if (offset == 0) return 0;          // `xor eax,eax`
//   return base + offset;
// No calls, no globals. Callers: vtable slots only (0x006617C4 ...). Convention from the asm (ECX = this read first, `RET 4`, one stack argument).
// Verified in the function lab (tests/lab/FUN_005ed050.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005ed050(void* self, void* /*edx*/, uint32_t offset) {
    const uint32_t base = h2::rd<uint32_t>(self, 0xA269);
    if (base == 0u) return base;
    if (offset == 0u) return 0u;
    return base + offset;
}

} // namespace h2::impl
