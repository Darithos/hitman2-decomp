// FUN_005dbee0 -- 0x005DBEE0 -- store five arguments into an object: four dwords at +0, +4, +8, +0xC and a WORD at +0x10; returns this.
//
//   uint32_t __thiscall FUN_005dbee0(void* this, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5);   // RET 0x14; callers 0x005DADD1, 0x005DAF91, 0x005DB479 (`mov ecx,..; call`)
//
//   [this+0x00] = a1 ; [this+0x04] = a2 ; [this+0x08] = a3 ; [this+0x0C] = a4 ; (word)[this+0x10] = (uint16_t)a5 ;   // only the low word of a5 (`mov cx,[esp+0x14] ; mov [eax+0x10],cx`)
//   return this;                                 // `mov eax,ecx` at the start; EAX is not touched again
//
// Verified in the function lab (tests/lab/FUN_005dbee0.cpp: bytes +0x12.. stay untouched, high word of a5 ignored). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005dbee0(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5) {
    h2::wr<uint32_t>(self, 0x00, a1);
    h2::wr<uint32_t>(self, 0x04, a2);
    h2::wr<uint32_t>(self, 0x08, a3);
    h2::wr<uint32_t>(self, 0x0C, a4);
    h2::wr<uint16_t>(self, 0x10, static_cast<uint16_t>(a5));
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
