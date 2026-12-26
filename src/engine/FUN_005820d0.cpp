// FUN_005820d0 -- 0x005820D0 -- assignment operator of a script-interface value holder (scene_if): `this` holds a pointer at +0 and a type byte at +4; type 4 means "owned object".
// Assigning `other` to `this` (when they are different objects): if this+4 == 4 call slot 10 ([vtable+0x28], no arguments) of the object this+0 points to (release); then, if other+4 == 4,
// take slot 9 ([vtable+0x24], no arguments) of the object other+0 points to and store its result in this+0, else copy the raw pointer other+0; finally copy the type byte this+4 = other+4.
// Returns this.
//
//   uint32_t __thiscall FUN_005820d0(void* this, void* other);   // RET 4: one stack argument
//   EAX AT THE RET: `this` (ESI) on every path, in full (mov eax,esi before both RETs); the early `je` (other == this) also returns this.
// Slot numbers 10 and 9 are the raw offsets 0x28 / 0x24 divided by 4 from the vtable pointer stored at the start of the pointed-to objects (no constructor/stored vtable address is known for them: the
// receivers are loaded pointers, so any class can sit there). The slot targets pop no stack bytes as far as the original pushes none (not confirmed from the targets).
// Reads are in the original's order: other+4 is read twice (compare, then the byte copy), other+0 is read AFTER the first virtual call. Verified in tests/lab/FUN_005820d0.cpp. Not hooked.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005820d0(void* self, void* /*edx*/, void* other) {
    if (other == self) return (uint32_t)(uintptr_t)self;
    if (h2::rd<uint8_t>(self, 4) == 4) {
        h2::vcall<uint32_t>(h2::rdp(self, 0), 10);
    }
    if (h2::rd<uint8_t>(other, 4) == 4) {
        void* const obj = h2::rdp(other, 0);
        const uint32_t v = h2::vcall<uint32_t>(obj, 9);
        h2::wr<uint32_t>(self, 0, v);
        h2::wr<uint8_t>(self, 4, h2::rd<uint8_t>(other, 4));
        return (uint32_t)(uintptr_t)self;
    }
    h2::wr<uint32_t>(self, 0, h2::rd<uint32_t>(other, 0));
    h2::wr<uint8_t>(self, 4, h2::rd<uint8_t>(other, 4));
    return (uint32_t)(uintptr_t)self;
}

} // namespace h2::impl
