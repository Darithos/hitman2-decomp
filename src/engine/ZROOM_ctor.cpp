// ZROOM constructor -- 0x0044E340 -- runs the base-class (ZTreeGroup) constructor 0x00455480 with the same three arguments, clears the room's fields, installs the vtable.
//
//   ZROOM* __thiscall ZROOM_ctor(ZROOM* this, uint32_t a1, uint32_t a2, uint32_t a3);   // RET 12; EAX = this
//
// 1. callThis(0x00455480, this, a1, a2, a3)      (base ctor, RET 12; its result is ignored)
// 2. f = *(uint32_t*)(this + 0x30)               (read AFTER the base ctor: it may have changed it)
// 3. zero dwords at +0xB3, +0x83, +0x8B, +0x97, +0x9B, +0x9F, +0xA3, +0x8F, +0xA7, +0xAB, +0xAF, +0x93   (all unaligned, none overlapping)
// 4. *(uint32_t*)this = 0x00645888 (ZROOM vtable, written AFTER the base call so it overwrites the base ctor's vtable);  *(uint32_t*)(this + 0x87) = 0xFFFFFFFF
// 5. *(uint32_t*)(this + 0x30) = f & 0xFCFFFFFF
// 6. EAX = this (ESI = ECX at entry)
// Verified in the function lab (tests/lab/ZROOM_ctor.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZROOM_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x00455480, self, a1, a2, a3);
    uint32_t flags = rd<uint32_t>(self, 0x30);
    wr<uint32_t>(self, 0xB3, 0u);
    wr<uint32_t>(self, 0x83, 0u);
    wr<uint32_t>(self, 0x8B, 0u);
    wr<uint32_t>(self, 0x97, 0u);
    wr<uint32_t>(self, 0x9B, 0u);
    wr<uint32_t>(self, 0x9F, 0u);
    wr<uint32_t>(self, 0xA3, 0u);
    wr<uint32_t>(self, 0x8F, 0u);
    flags &= 0xFCFFFFFFu;
    wr<uint32_t>(self, 0xA7, 0u);
    wr<uint32_t>(self, 0xAB, 0u);
    wr<uint32_t>(self, 0xAF, 0u);
    wr<uint32_t>(self, 0x93, 0u);
    wr<uint32_t>(self, 0x0, 0x00645888u);
    wr<uint32_t>(self, 0x87, 0xFFFFFFFFu);
    wr<uint32_t>(self, 0x30, flags);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
