// ZOMNILIGHT constructor -- 0x004435E0 -- runs the base-class constructor 0x00442970 with the same three arguments, then installs the vtable 0x00642880.
//
//   ZOMNILIGHT* __thiscall ZOMNILIGHT_ctor(ZOMNILIGHT* this, uint32_t a1, uint32_t a2, uint32_t a3);   // RET 12; EAX = this
//
// 1. callThis(0x00442970, this, a1, a2, a3)      (base ctor, __thiscall, 3 stack args, RET 12; its result is ignored)
// 2. *(uint32_t*)this = 0x00642880               (AFTER the base call, so it overwrites the vtable the base ctor stored at +0)
// 3. EAX = this (ESI = ECX at entry; `mov eax, esi` is the last write to EAX)
// The arguments are re-pushed in the same order as they came in (a1 first on the callee side).
// Verified in the function lab (tests/lab/ZOMNILIGHT_ctor.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZOMNILIGHT_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x00442970, self, a1, a2, a3);
    wr<uint32_t>(self, 0x0, 0x00642880u);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
