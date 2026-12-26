// FUN_005e1fb0 -- 0x005E1FB0 -- reset an iterator-like record at this+0x18: {container*, index, limit}: index = 0, limit = container->limit (dword at container+8). Returns the record's address.
//
//   void* __thiscall FUN_005e1fb0(void* this);        // plain RET, no stack argument; EAX = this + 0x18 (`lea eax,[ecx+0x18]`, all of EAX); vtable slot only (data ref 0x00661344)
//
//   p = this + 0x18;
//   q = [p];                                          // read first
//   [p+4] = 0;                                        // written BEFORE [q+8] is read: when q aliases the record (q+8 == p+4) the 0 is what gets copied
//   [p+8] = [q+8];
//   return p;
//
// Verified in the function lab (tests/lab/FUN_005e1fb0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

void* __fastcall FUN_005e1fb0(void* self, void* /*edx*/) {
    uint8_t* const p = static_cast<uint8_t*>(self) + 0x18;
    void* const q = h2::rdp(p, 0);
    h2::wr<uint32_t>(p, 4, 0u);
    const uint32_t lim = h2::rd<uint32_t>(q, 8);
    h2::wr<uint32_t>(p, 8, lim);
    return p;
}

} // namespace h2::impl
