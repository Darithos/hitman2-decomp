// ZHM2MovementAction_AnimEnd -- 0x0052B880 -- zhitman2movements.cpp: end-of-animation reset of a movement-action object: sets this+0x86 = 1, clears this+0x55, the dword at this+0x87 (unaligned) and this+0x20,
// then through the owner pointer stored at this+0x21 (re-read every time, as the original does) clears bit 8 and bit 9 of the dword at owner+0xB61 and the bytes owner+0x1162 and owner+0x11EE.
//
//   uint32_t __thiscall ZHM2MovementAction_AnimEnd(void* this);        // plain RET, no stack argument; EAX = the owner pointer read for the owner+0x1162 store (the third load of this+0x21)
//
// Verified in the function lab (tests/lab/ZHM2MovementAction_AnimEnd.cpp). Not hooked into the game. Size 66.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZHM2MovementAction_AnimEnd(void* self, void* /*edx*/) {
    void* const o1 = h2::rdp(self, 0x21);
    h2::wr<uint8_t>(self, 0x86, 1);
    h2::wr<uint8_t>(self, 0x55, 0);
    h2::wr<uint32_t>(self, 0x87, 0);
    h2::wr<uint8_t>(self, 0x20, 0);
    h2::wr<uint32_t>(o1, 0xB61, h2::rd<uint32_t>(o1, 0xB61) & 0xFFFFFEFFu);
    void* const o2 = h2::rdp(self, 0x21);
    h2::wr<uint32_t>(o2, 0xB61, h2::rd<uint32_t>(o2, 0xB61) & 0xFFFFFDFFu);
    void* const o3 = h2::rdp(self, 0x21);
    h2::wr<uint8_t>(o3, 0x1162, 0);
    void* const o4 = h2::rdp(self, 0x21);
    h2::wr<uint8_t>(o4, 0x11EE, 0);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(o3));
}

} // namespace h2::impl
