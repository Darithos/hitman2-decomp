// ZAllocMany vtable slot 172 -- 0x004606C0 -- save: clear bit 6 of this->0x08, write the dword this->0x7C to the stream (0x0042BDC0). Returns a bool in AL (always true).
//
//   uint32_t __thiscall ZAllocMany_vf172(ZAllocMany* this, void* stream);          // RET 4; EAX = (0x0042BDC0 result & 0xFFFFFF00) | 1
//
// this->0x08 &= 0xFFFFFFBF;
// r = 0x0042BDC0(stream, this->0x7C)         (__thiscall on the stream, RET 4; the VALUE of the dword is the stack argument: the original loads it into the pushed slot)
// return (r & 0xFFFFFF00) | 1;               (`mov al,1` right after the call: only AL is written, so EAX bits 8..31 are the callee's)
//
// EAX AT THE RET: only AL is defined by this function (`mov al,1`); the upper 24 bits are the 0x0042BDC0 result. That callee writes EAX in full on its only path
// (mov eax,esi = the stream pointer), so the caller's EAX before the call cannot leak: a plain callThis is exact. Declared uint32_t so those bits are reproduced.
// Verified in the function lab (tests/lab/ZAllocMany_vf172.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZAllocMany_vf172(void* self, void* /*edx*/, void* stream) {
    wr<uint32_t>(self, 0x08, rd<uint32_t>(self, 0x08) & 0xFFFFFFBFu);
    const uint32_t r = h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, 0x7C));
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
