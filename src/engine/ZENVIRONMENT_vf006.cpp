// ZENVIRONMENT vtable slot 6 -- 0x004432E0 -- forward to 0x00442B10 (the ZLIGHT slot-6 body) and normalise AL to 0/1.
//
//   uint32_t __thiscall ZENVIRONMENT_vf006(ZENVIRONMENT* this, uint32_t arg);       // RET 4; EAX = (callee EAX & 0xFFFFFF00) | (AL != 0)
//
// r = 0x00442B10(ECX = this, 1 stack arg = arg);          // thiscall; ECX is passed through unchanged
// `test al,al; setnz al` rewrites ONLY AL: bits 8..31 of EAX stay whatever the callee left there, so the result is NOT a clean bool and is declared uint32_t
// (the callee's upper bits are returned as they are).
// Verified in the function lab (tests/lab/ZENVIRONMENT_vf006.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZENVIRONMENT_vf006(void* self, void* /*edx*/, uint32_t arg) {
    const uint32_t r = h2::callThis<uint32_t>(0x00442B10, self, arg);
    return (r & 0xFFFFFF00u) | (((r & 0xFFu) != 0u) ? 1u : 0u);
}

} // namespace h2::impl
