// ZMotionBlur constructor -- 0x0042EDC0 -- run the ZSTDOBJ base constructor, then initialise the motion-blur members: a zeroed dword per slot, the vtable pointer and a table of 16 slot pointers.
//
//   ZMotionBlur* __thiscall ZMotionBlur_ctor(ZMotionBlur* this, uint32_t a1, uint32_t a2, uint32_t a3);   // RET 12; EAX = this (ALWAYS: `mov eax,esi`; the base ctor result is ignored)
//
// 0x00455100(this, a1, a2, a3)                  (ZSTDOBJ_ctor, __thiscall, RET 12; the asm pushes a3, a2, a1 in that order = the three stack arguments passed through unchanged; result ignored)
// *(uint32_t*)(this + 0x18) = 0;
// for i in 0..15:  *(uint32_t*)(this + 0x98 + 0x41*i) = 0;       (slots are 0x41 bytes apart, so these stores are UNALIGNED; this+0x98 = (this+0x5c)+0x3c)
// *(uint32_t*)(this + 0x00)  = 0x0063FF00;                       (vtable pointer)
// *(uint32_t*)(this + 0x46C) = 0;
// for i in 0..15:  *(uint32_t*)(this + 0x1C + 4*i) = (this + 0x5C) + 0x41*i;   (pointer table to the slots; the pointer value is computed from the OBJECT ADDRESS)
// return this;
//
// The first loop covers this+0x98 .. this+0x46B (last store: dword at 0x98+0x41*15 = 0x467 .. 0x46A); this+0x46C is separate. The store order is kept (the base ctor first).
// Verified in the function lab (tests/lab/ZMotionBlur_ctor.cpp), full 32-bit EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZMotionBlur_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x00455100, self, a1, a2, a3);
    const uint32_t slots = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)) + 0x5Cu;
    wr<uint32_t>(self, 0x18, 0u);
    for (uintptr_t i = 0; i < 16; ++i) wr<uint32_t>(self, 0x5C + 0x3C + 0x41 * i, 0u);
    wr<uint32_t>(self, 0x00, 0x0063FF00u);
    wr<uint32_t>(self, 0x46C, 0u);
    for (uintptr_t i = 0; i < 16; ++i) wr<uint32_t>(self, 0x1C + 4 * i, slots + 0x41u * static_cast<uint32_t>(i));
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
