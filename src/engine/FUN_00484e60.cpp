// FUN_00484e60 -- 0x00484E60 -- constructor of a ZLnkAction subclass (vtable 0x0064B3BC): store five arguments, clear two fields, set the vtable. Returns this.
//
//   void* __thiscall FUN_00484e60(void* this, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5);   // RET 0x14 (callers 0x0048101D ActionPickupItem, 0x00480C9C / 0x00480CE6 CreateLnkAction)
//
//   [this+0x04] = a1 ; [this+0x0C] = a2 ; [this+0x10] = a3 ;
//   (uint8)[this+0x18] = (uint8)a5 ;                 // `mov dl,[esp+0x14]` : only the low byte of the fifth argument is read and stored
//   (uint32)[this+0x19] = a4 ;                       // an unaligned dword write at +0x19 .. +0x1C
//   [this+0x08] = 0 ; [this+0x14] = 0 ; [this+0x00] = 0x0064B3BC ;
//   return this ;                                    // `mov eax,ecx` at the start, EAX never changes (all of EAX)
//
// Verified in the function lab (tests/lab/FUN_00484e60.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

void* __fastcall FUN_00484e60(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5) {
    h2::wr<uint32_t>(self, 0x0C, a2);
    h2::wr<uint32_t>(self, 0x10, a3);
    h2::wr<uint32_t>(self, 0x04, a1);
    h2::wr<uint8_t>(self, 0x18, static_cast<uint8_t>(a5));
    h2::wr<uint32_t>(self, 0x08, 0u);
    h2::wr<uint32_t>(self, 0x19, a4);
    h2::wr<uint32_t>(self, 0x00, 0x0064B3BCu);
    h2::wr<uint32_t>(self, 0x14, 0u);
    return self;
}

} // namespace h2::impl
