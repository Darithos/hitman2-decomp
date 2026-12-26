// FUN_005fa370 -- 0x005FA370 -- reset method of a packed engine-database buffer object (enginedatabase.cpp): detach an owned child when in state 3, clear flags, zero a 0x100A-dword buffer.
//
//   uint32_t __thiscall FUN_005fa370(void* this);       // plain RET, no stack argument; EAX = 0 (`xor eax,eax` before the `rep stosd`, never written again)
//
//   if ([this+0x61] == 3 && (p = [this+0x21]) != 0) { byte [p+0x48] = 0; [this+0x21] = 0; }
//   byte [this+0x66] = 0; byte [this+0x69] = 0; byte [this+0x68] = 0;
//   [this+0x5D] = 0; [this+0x4D] = 0; [this+0x49] = 0; [this+0x59] = 0; [this+0x55] = 0;
//   [this+0x61] = 1;
//   rep stosd: 0x100A dwords of 0 at this+0x6B (direction flag clear: ascending);
//   [this+0x21] = 0; [this+0x10] = 0 (dword);
//   return 0;
// Verified in the function lab (tests/lab/FUN_005fa370.cpp; the string op `rep stosd` is replaced by a C++ loop of dword stores, ascending). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005fa370(void* self, void* /*edx*/) {
    if (h2::rd<uint32_t>(self, 0x61) == 3u) {
        void* const child = h2::rdp(self, 0x21);
        if (child != nullptr) {
            h2::wr<uint8_t>(child, 0x48, 0);
            h2::wr<uint32_t>(self, 0x21, 0u);
        }
    }
    h2::wr<uint8_t>(self, 0x66, 0);
    h2::wr<uint8_t>(self, 0x69, 0);
    h2::wr<uint8_t>(self, 0x68, 0);
    h2::wr<uint32_t>(self, 0x5D, 0u);
    h2::wr<uint32_t>(self, 0x4D, 0u);
    h2::wr<uint32_t>(self, 0x49, 0u);
    h2::wr<uint32_t>(self, 0x59, 0u);
    h2::wr<uint32_t>(self, 0x55, 0u);
    h2::wr<uint32_t>(self, 0x61, 1u);
    for (uint32_t i = 0; i < 0x100Au; ++i) h2::wr<uint32_t>(self, 0x6B + 4u * i, 0u);
    h2::wr<uint32_t>(self, 0x21, 0u);
    h2::wr<uint32_t>(self, 0x10, 0u);
    return 0u;
}

} // namespace h2::impl
