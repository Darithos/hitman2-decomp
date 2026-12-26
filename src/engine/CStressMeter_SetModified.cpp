// CStressMeter_SetModified -- 0x00560050 -- (stressmeter.cpp; referenced only from a vtable slot, 0x0065D248): store the low byte of the stack argument into the byte at +0x95 of four
// child objects whose pointers sit in this.
//
//   uint32_t __thiscall CStressMeter_SetModified(void* this, uint32_t value);   // RET 4; EAX = the CALLER's EAX with only AL replaced by the low byte of `value`
//
//   al = (uint8_t)value
//   [[this+0x86] + 0x95] = al ; [[this+0x8A] + 0x95] = al ; [[this+0x7E] + 0x95] = al ; [[this+0x82] + 0x95] = al      // in this order; each pointer is read just before its store
//
// The pointers are read one at a time, in that order, after the previous store (they could alias the stored byte): each `rdp` below is followed by its `wr` before the next read.
// The last pointer load overwrites ECX, the others EDX; the original never touches EAX beyond `mov al,[esp+4]`, so EAX = `entryEax` with AL replaced (the hook stub copies the caller's
// EAX into EDX for the functions whose second parameter is named `entryEax`). The child pointers are not tested for null (the original dereferences them unchecked).
// Verified in the function lab (tests/lab/CStressMeter_SetModified.cpp), full EAX compared through lab::EaxThunk. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall CStressMeter_SetModified(void* self, uint32_t entryEax, uint32_t value) {
    const uint8_t al = static_cast<uint8_t>(value);
    h2::wr<uint8_t>(h2::rdp(self, 0x86), 0x95, al);
    h2::wr<uint8_t>(h2::rdp(self, 0x8A), 0x95, al);
    h2::wr<uint8_t>(h2::rdp(self, 0x7E), 0x95, al);
    h2::wr<uint8_t>(h2::rdp(self, 0x82), 0x95, al);
    return (entryEax & 0xFFFFFF00u) | al;
}

} // namespace h2::impl
