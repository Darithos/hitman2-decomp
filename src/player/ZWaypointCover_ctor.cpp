// ZWaypointCover constructor -- 0x0050E850 -- runs the base-class constructor 0x00455100 (ZSTDOBJ_ctor) with the same three arguments, then initialises the cover fields and installs the vtable 0x006580F0.
//
//   ZWaypointCover* __thiscall ZWaypointCover_ctor(ZWaypointCover* this, uint32_t a1, uint32_t a2, uint32_t a3);   // RET 12; EAX = this
//
// 1. callThis(0x00455100, this, a1, a2, a3)      (base ctor, __thiscall, RET 12; its result is ignored)
// 2. *(uint32_t*)(this + 0x18) = 0;  *(uint8_t*)(this + 0x20) = 0;
// 3. *(uint32_t*)this = 0x006580F0               (written AFTER the base call, so it overwrites whatever the base ctor stored at +0)
// 4. *(uint32_t*)(this + 0x1C) = 0x3FC90FDB      (the float 1.5707964 = pi/2)
// 5. EAX = this (ESI = ECX at entry)
// Only the bytes +0x00..+0x03, +0x18..+0x1F (dword 0x18, dword 0x1C) and +0x20 (one byte) are written by the constructor itself. Byte +0x21.. stay as the base ctor left them.
// Verified in the function lab (tests/lab/ZWaypointCover_ctor.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZWaypointCover_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x00455100, self, a1, a2, a3);
    wr<uint32_t>(self, 0x18, 0u);
    wr<uint8_t>(self, 0x20, 0);
    wr<uint32_t>(self, 0x0, 0x006580F0u);
    wr<uint32_t>(self, 0x1C, 0x3FC90FDBu);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
