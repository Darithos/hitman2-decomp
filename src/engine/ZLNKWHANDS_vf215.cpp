// ZLNKWHANDS vtable slot 215 -- 0x00480900 -- reset: run the base reset 0x00470C80 and the sub-object reset 0x0046F9B0, then clear the aim/offset fields and set the scale at +0x205 to 1.0.
//
//   uint32_t __thiscall ZLNKWHANDS_vf215(ZLNKWHANDS* this);                 // plain RET; EAX = 0 (`xor eax,eax`, kept: the last EAX write)
//
// 1. callThis(0x00470C80, this)                 -- base reset (__thiscall, no stack args, plain RET); result ignored
// 2. callThis(0x0046F9B0, this + 0x293)         -- reset of the embedded sub-object at +0x293 (__thiscall, no stack args, plain RET); result ignored
// 3. zero the dwords at +0x3DD, +0x3E1, +0x3E5, +0x3E9, +0x3ED, +0x3F1, +0x3F5, +0x3F9, +0x3FD and the BYTE at +0x40E; *(uint32_t*)(this + 0x205) = 0x3F800000 (1.0f)
// 4. return 0u                                  -- the original ends with `xor eax,eax` (all of EAX), so uint32_t 0, not a bool
// Verified in the function lab (tests/lab/ZLNKWHANDS_vf215.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLNKWHANDS_vf215(void* self, void* /*edx*/) {
    h2::callThis<uint32_t>(0x00470C80, self);
    h2::callThis<uint32_t>(0x0046F9B0, static_cast<uint8_t*>(self) + 0x293);
    wr<uint32_t>(self, 0x3DD, 0u);
    wr<uint32_t>(self, 0x3E1, 0u);
    wr<uint32_t>(self, 0x3E5, 0u);
    wr<uint32_t>(self, 0x3E9, 0u);
    wr<uint32_t>(self, 0x3ED, 0u);
    wr<uint32_t>(self, 0x3F1, 0u);
    wr<uint32_t>(self, 0x3F5, 0u);
    wr<uint32_t>(self, 0x3F9, 0u);
    wr<uint32_t>(self, 0x3FD, 0u);
    wr<uint8_t>(self, 0x40E, 0);
    wr<uint32_t>(self, 0x205, 0x3F800000u);
    return 0u;
}

} // namespace h2::impl
