// ZItem vtable slot 54 -- 0x004793A0 -- a bare tail jump to 0x004749B0 (the 7-argument item routine).
//
//   uint32_t __thiscall ZItem_vf054(ZItem* this, uint32_t a1, ..., uint32_t a7);     // RET 28 (the callee's); EAX = the callee's result
//
// return callThis(0x004749B0, this, a1, a2, a3, a4, a5, a6, a7);                      // `jmp 0x004749b0`, ECX = this, the 7 stack arguments are the callee's
// The argument count is the callee's `RET 0x1C` (its only RET, at 0x00474C5C) = 7 dwords. 0x004749B0 writes EAX first
// (mov eax,[esi+8]) and on every path to its RET (0x00474C56: EAX = [esi+8] or the 0x004347F0 result), so the entry EAX is no input. Arguments are opaque 4-byte values here.
// Verified in the function lab (tests/lab/ZItem_vf054.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZItem_vf054(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7) {
    return h2::callThis<uint32_t>(0x004749B0, self, a1, a2, a3, a4, a5, a6, a7);
}

} // namespace h2::impl
