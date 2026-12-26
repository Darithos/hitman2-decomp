// FUN_0057da10 -- 0x0057DA10 -- constructor of the Item_If interface class (vtable 0x0065D918): set the three header fields and return this.
//
//   void* __thiscall FUN_0057da10(void* this, uint32_t unused);        // RET 4 (the one pushed argument is never read); EAX = this
//
//   [this+4] = 1;  [this+8] = 0;  [this+0] = 0x0065D918;           // stores in this order; the vtable pointer is stored LAST
//   return this;                                                   // `mov eax,ecx` first, EAX is never written again
//
// Caller: 0x0057DB5C (FUN_0057DB40, the singleton creator). Stored vtable 0x0065D918: slot 0 = 0x0057DA40, slot 5 = 0x0057DFD0.
// Verified in the function lab (tests/lab/FUN_0057da10.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_0057da10(void* self, void* /*edx*/, uint32_t /*unused*/) {
    h2::wr<uint32_t>(self, 4, 1u);
    h2::wr<uint32_t>(self, 8, 0u);
    h2::wr<uint32_t>(self, 0, 0x0065D918u);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
