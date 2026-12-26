// ZHM2Camera1stp_Init -- 0x004EC160 -- first-person camera Init: base setup, camera base Init(a, b), then (when the first byte of the object that *b points at has (byte & 0x3F) == 8)
// resolves a geometry reference (0x005C1430 on b) through the engine object and keeps it at this+0x1E2; finally resets a block of fields.
//
//   uint32_t __thiscall ZHM2Camera1stp_Init(ZHM2Camera1stp* this, uint32_t a, void** b);   // RET 8; EAX = 0 (xor eax,eax before the epilogue, on every path)
//
// callThis(0x004ECE60, this);                     // InitData-like helper, plain RET, no stack argument
// callThis(0x004E9F00, this, a, b);               // base Init, RET 8 (push edi=b, push eax=a)
// al = *(uint8_t*)*b;  al &= 0x3F;                // the original also tests `movsx edx,al ; cmp edx,0xFF ; jz skip-the-AND`: movsx never yields 0x000000FF, so the AND always runs
// if (al == 8) { this->0x1E2 = 0x00424330([g_pSysInterface+0x98], 0x005C1430(b)); }
// this->0x1A1 = this->0x1A5 = this->0x1A9 = 0;  this->0x12C = this->0x128 = 0xBF800000;  this->0x138 = 0;  this->0x1E1 = 0;  this->0x1E6 = 0xBF9C61AA;
//
// Global read: g_pSysInterface 0x006A8C64 (pointer, unchecked) only on the al == 8 path. No result of a call reaches EAX (callee-EAX rule: not applicable).
// Pad / dead code: the `jz 0x004EC18B` (cmp edx,0xFF) is never taken; its instruction is executed (cov counts instructions).
// Verified in the function lab (tests/lab/ZHM2Camera1stp_Init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZHM2Camera1stp_Init(void* self, void* /*edx*/, uint32_t a, void* b) {
    h2::callThis<uint32_t>(0x004ECE60, self);
    h2::callThis<uint32_t>(0x004E9F00, self, a, b);
    const void* const inner = h2::rdp(b, 0);
    uint8_t al = h2::rd<uint8_t>(inner, 0);
    al &= 0x3F;
    if (al == 8) {
        const uint32_t ref = h2::callThis<uint32_t>(0x005C1430, b);
        const void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
        const uint32_t v = h2::callThis<uint32_t>(0x00424330, engine, ref);
        h2::wr<uint32_t>(self, 0x1E2, v);
    }
    h2::wr<uint32_t>(self, 0x1A1, 0u);
    h2::wr<uint32_t>(self, 0x1A5, 0u);
    h2::wr<uint32_t>(self, 0x1A9, 0u);
    h2::wr<uint32_t>(self, 0x12C, 0xBF800000u);
    h2::wr<uint32_t>(self, 0x128, 0xBF800000u);
    h2::wr<uint8_t>(self, 0x138, 0);
    h2::wr<uint8_t>(self, 0x1E1, 0);
    h2::wr<uint32_t>(self, 0x1E6, 0xBF9C61AAu);
    return 0u;
}

} // namespace h2::impl
