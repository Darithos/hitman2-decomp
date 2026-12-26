// CConfigReader_ResetMappingStruct -- 0x00406C50 -- configreader.cpp: reset a mapping record `p` (stack argument) to "unassigned" (-1 in two 4-dword tables, zero flags) and clear two dwords of `this`.
//
//   uint32_t __thiscall CConfigReader_ResetMappingStruct(void* this, void* p);   // RET 4, ECX read first (this+0x243 / +0x247 written); EAX = p (the stack argument, `mov eax,[esp+4]` at entry)
//
//   byte[p+0xA0]=0; [p+0xA1]=0; byte[p+0xA5]=0; byte[p+0xA6]=0;
//   for (i = 0; i < 4; ++i) { [p+0x80+4i] = -1; [p+0x90+4i] = -1; }
//   [this+0x247]=0; [this+0x243]=0; [p+0xA7]=0; [p+0xAB]=0;        // writes in this order (p and this may alias)
//
// pad 00406C7B (5 bytes, skipped): the original's loop head is preceded by `nop ; lea esp,[esp]` alignment filler (executed once, no effect).
// Verified in the function lab (tests/lab/CConfigReader_ResetMappingStruct.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall CConfigReader_ResetMappingStruct(void* self, void* /*edx*/, void* p) {
    h2::wr<uint8_t>(p, 0xA0, 0);
    h2::wr<uint32_t>(p, 0xA1, 0u);
    h2::wr<uint8_t>(p, 0xA5, 0);
    h2::wr<uint8_t>(p, 0xA6, 0);
    for (uint32_t i = 0; i < 4u; ++i) {
        h2::wr<uint32_t>(p, 0x80u + 4u * i, 0xFFFFFFFFu);
        h2::wr<uint32_t>(p, 0x90u + 4u * i, 0xFFFFFFFFu);
    }
    h2::wr<uint32_t>(self, 0x247, 0u);
    h2::wr<uint32_t>(self, 0x243, 0u);
    h2::wr<uint32_t>(p, 0xA7, 0u);
    h2::wr<uint32_t>(p, 0xAB, 0u);
    return reinterpret_cast<uint32_t>(p);
}

} // namespace h2::impl
