// FUN_005e20b0 -- 0x005E20B0 -- SDL engine method (slot 4 of the class with vtable 0x006612F8): run 0x005E12B0(this, a0, a1), ask a0 for a string through its vf20, copy that string into this+0x24.
//
//   uint32_t __thiscall FUN_005e20b0(void* this, void* a0, uint32_t a1);     // RET 8 (vtable-only slot, data ref 0x00661308; no direct caller)
//
//   0x005E12B0(this, a0, a1);                 // __thiscall, two stack arguments (RET 8), ECX = this; result dead
//   a0.vf20(&a1);                             // call [vt+0x50], ONE stack argument = the ADDRESS of the caller's own argument slot a1 (`lea eax,[esp+0x10]`): the callee may overwrite a1 (a 4-byte pointer)
//   p = a1;                                   // RE-READ from the slot after the call (`mov eax,[esp+0x10]`)
//   do { c = *p; this[0x24 + (p - p0)] = c; ++p; } while (c != 0);      // strcpy of the string at p into this+0x24, byte by byte
//   return p;                                 // EAX = the source pointer one past the terminating NUL (all of EAX)
// R2: the out-slot is ONE dword in the original (the caller's argument slot): `uint32_t slot` here, room for exactly the 4 bytes the original offers.
// The vf20 result is dead (the copy loop overwrites EAX), so the vcall needs no preload thunk. The receiver of vf20 is the argument object a0 (class unknown).
// Verified in the function lab (tests/lab/FUN_005e20b0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005e20b0(void* self, void* /*edx*/, void* a0, uint32_t a1) {
    h2::callThis<uint32_t>(0x005E12B0, self, a0, a1);
    uint32_t slot = a1;
    h2::vcall<uint32_t>(a0, 20, &slot);
    const uint8_t* src = reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(slot));
    uint8_t* dst = static_cast<uint8_t*>(self) + 0x24;
    uint8_t ch;
    do {
        ch = *src;
        *dst = ch;
        ++dst;
        ++src;
    } while (ch != 0);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(src));
}

} // namespace h2::impl
