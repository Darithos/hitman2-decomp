// ZActor::vf348 -- 0x00469F20 -- this->0x6A2 = vf130(<the constant at 0x006867C8>); returns that result.
//
//   uint32_t __thiscall ZActor_vf348(ZActor* this);                                                   // RET; EAX = the vf130 result (the value just stored; callers use it)
//
// return this->0x6A2 = this.vf130((const void*)0x006867C8);                                           // unaligned 32-bit store; MOV [ESI+0x6A2],EAX leaves EAX alone
// (It was `void` until 2026-10-11: the original never overwrites the vf130 result in EAX before its RET.)
// For the ZActor family vf130 is ZLNKOBJ_vf130 (0x0047C630): 0 when its +0x5C is null, else the result of a vf6 call on one of its sub-objects.
// Verified in the function lab (tests/lab/ZActor_vf348.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZActor_vf348(void* self, void* /*edx*/) {
    const uint32_t r = h2::vcall<uint32_t>(self, 130, reinterpret_cast<const void*>(static_cast<uintptr_t>(0x006867C8u)));
    wr<uint32_t>(self, 0x6A2, r);
    return r;
}

} // namespace h2::impl
