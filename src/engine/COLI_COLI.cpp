// COLI_COLI -- 0x005C5CC0 -- COLI::COLI(): constructor of the collision-result record (engine/zstdlib extpolymath).
//
//   void* __thiscall COLI_COLI(void* this);          // plain RET, no stack argument (callers: `mov ecx,<obj> ; call 0x005C5CC0`, e.g. 0x004635FF, 0x004863B4: the result is used as the object)
//
//   [this+0x34] = 1.0f (0x3F800000)   // t
//   [this+0x44] = 0                   // ColiRef
//   [this+0x6C] = 1 (one byte)        // m_bBothSides (the PS2 twin writes a whole dword; the PC code stores one byte)
//   return this;                      // `mov eax,ecx` is the first instruction: EAX = this on the only path, all of EAX
//
// Verified in the function lab (tests/lab/COLI_COLI.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

void* __fastcall COLI_COLI(void* self, void* /*edx*/) {
    h2::wr<uint32_t>(self, 0x34, 0x3F800000u);
    h2::wr<uint32_t>(self, 0x44, 0u);
    h2::wr<uint8_t>(self, 0x6C, 1u);
    return self;
}

} // namespace h2::impl
