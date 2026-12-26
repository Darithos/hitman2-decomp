// ZWaypointHelp constructor -- 0x0050FD40 -- runs the base-class constructor 0x00455100 (ZSTDOBJ_ctor) with the same three arguments, then installs the vtable 0x00658520.
//
//   ZWaypointHelp* __thiscall ZWaypointHelp_ctor(ZWaypointHelp* this, uint32_t a1, uint32_t a2, uint32_t a3);   // RET 12; EAX = this
//
// 1. callThis(0x00455100, this, a1, a2, a3)      (base ctor, __thiscall, RET 12; its result is ignored)
// 2. *(uint32_t*)this = 0x00658520               (written AFTER the base call, so it overwrites whatever the base ctor stored at +0)
// 3. EAX = this (ESI = ECX at entry)
// The vtable pointer is the only byte range the constructor itself writes. Verified in the function lab (tests/lab/ZWaypointHelp_ctor.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZWaypointHelp_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x00455100, self, a1, a2, a3);
    wr<uint32_t>(self, 0x0, 0x00658520u);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
