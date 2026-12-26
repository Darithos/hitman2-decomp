// ZTRACKLNKHM2 vtable slot 468 -- 0x0050D230 -- forward to the 0x0050D1F0 setup with the first argument and the result of this.vf009().
//
//   uint32_t __thiscall ZTRACKLNKHM2_vf468(ZTRACKLNKHM2* this, uint32_t arg, uint32_t arg2);     // RET 8: two stack dwords; the second one is never read
//
// v = this.vf009();                                        // [eax+0x24], no stack args
// return callThis(0x0050D1F0, this, arg, v);               // __thiscall, 2 stack args (arg first, then v), RET 8; its EAX stays in EAX at the RET
//
// EAX AT THE RET: the result of 0x0050D1F0. That callee ends with three calls of 0x005C1240 (which writes all of EAX first: `xor eax,eax`), then two byte stores and `pop esi / ret 8`:
// not leaky, so the plain pass-through is right (the lab mock returns a random full EAX). vf009 of the leaf class ZTRACKLNKHM2 (0x0043EDE0) is not leaky either (its result is only pushed).
// Verified in the function lab (tests/lab/ZTRACKLNKHM2_vf468.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZTRACKLNKHM2_vf468(void* self, void* /*edx*/, uint32_t arg, uint32_t /*arg2: popped by RET 8, unused*/) {
    const uint32_t v = h2::vcall<uint32_t>(self, 9);
    return h2::callThis<uint32_t>(0x0050D1F0, self, arg, v);
}

} // namespace h2::impl
