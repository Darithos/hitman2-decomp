// ZWINOBJ vtable slot 28 -- 0x004BA1B0 -- compare the 9 dwords (36 bytes) at *(this+8) with the 9 dwords at `val`; when they differ call 0x0043D170 (ZGEOM_vf028: ecx = *(this+8), tail jmp 0x005BC4B0) with `val` and set the byte this+0x95.
//
//   uint32_t __thiscall ZWINOBJ_vf028(ZWINOBJ* this, const void* val);   // RET 4
//
// EAX: equal -> `val` (EAX was loaded with the argument and `repe cmpsd` does not touch it); different -> the result of the 0x0043D170 call (the `mov byte [this+0x95],1` leaves it).
// `repe cmpsd` (ecx = 9) reads dword by dword and stops at the first difference (no memory is written); 0x0043D170 -> 0x005BC4B0: RET 4, leaky-EAX audit says it never returns the entry EAX.
// Verified in the function lab (tests/lab/ZWINOBJ_vf028.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZWINOBJ_vf028(void* self, void* /*edx*/, const void* val) {
    const uint8_t* a = static_cast<const uint8_t*>(h2::rdp(self, 8));      // EDI
    const uint8_t* b = static_cast<const uint8_t*>(val);                   // ESI
    bool equal = true;
    for (uint32_t n = 9; n != 0; --n) {                                    // repe cmpsd
        const uint32_t x = *reinterpret_cast<const volatile uint32_t*>(a);
        const uint32_t y = *reinterpret_cast<const volatile uint32_t*>(b);
        a += 4;
        b += 4;
        if (x != y) { equal = false; break; }
    }
    if (equal) return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(val));
    const uint32_t r = h2::callThis<uint32_t>(0x0043D170, self, val);
    h2::wr<uint8_t>(self, 0x95, 1);
    return r;
}

} // namespace h2::impl
