// FUN_00579e80 -- 0x00579E80 -- constructor body of the scriptfactory.cpp object (size 0xBD; allocated by 0x0057A290): initialises the fields and stores the vtable 0x0065D880 into [this].
//
//   uint32_t __thiscall FUN_00579e80(void* this);       // plain RET, no stack argument
//   EAX AT THE RET: `this` (mov eax,ecx at the top, never written afterwards).
//
//   this+0x04 = 1;  this+0x08 = 0;  this+0xAD = 0;  [this] = 0x0065D880;  this+0x76 (byte) = 0;  this+0x77 (byte) = 0;
//   this+0x81 = 0;  this+0x7D = 0;  this+0xB1 = 0;  this+0xB5 = 0;  this+0xB9 = 0;  this+0xA9 = 0;        // dwords, in this order
//
// The original also compares `this+0xAD` with the address of its own stack slot (`lea esi,[esp+4]`, `cmp edx,esi`) and, when equal, stores 0 to [this+0xAD] a second time. That store repeats the one done
// 0x1A bytes earlier (same address, same value 0), so it is unobservable and the C++ does not repeat it; the comparison is against a stack address and cannot hold for a heap object in the game.
// (The lab run reports 24/24 instructions executed, so its random stack layout did reach that store; both versions agree on the memory image.)
// Verified in the function lab (tests/lab/FUN_00579e80.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00579e80(void* self, void* /*edx*/) {
    using h2::wr;
    wr<uint32_t>(self, 0x04, 1u);
    wr<uint32_t>(self, 0x08, 0u);
    wr<uint32_t>(self, 0xAD, 0u);
    wr<uint32_t>(self, 0x00, 0x0065D880u);        // vtable
    wr<uint8_t>(self, 0x76, 0u);
    wr<uint8_t>(self, 0x77, 0u);
    wr<uint32_t>(self, 0x81, 0u);
    wr<uint32_t>(self, 0x7D, 0u);
    wr<uint32_t>(self, 0xB1, 0u);
    wr<uint32_t>(self, 0xB5, 0u);
    wr<uint32_t>(self, 0xB9, 0u);
    wr<uint32_t>(self, 0xA9, 0u);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
