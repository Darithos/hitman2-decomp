// FUN_005ece00 -- 0x005ECE00 -- vtable method (slot 38 of the sound classes with vtables 0x00661730 ...; also the target of the `jmp [eax+0x98]` in FUN_005ecff0): for every entry of the
// pointer array at this+0x803D (this+0x805D entries) that has a non-null pointer at +0x49, call the base method 0x005F9CC0 with that pointer.
//
//   uint32_t __thiscall FUN_005ece00(void* this);      // plain RET, no stack argument; EAX = the count [this+0x805D] as last read (all of EAX on every path)
//
//   n = (int32_t)[this+0x805D];
//   if (n <= 0) return n;                              // `jle`: EAX is the loaded count
//   i = 0;
//   do {
//       e = ((uint32_t*)[this+0x803D])[i];             // the array pointer is RE-READ every iteration
//       if (e != 0 && (p = [e+0x49]) != 0)             // unaligned dword at +0x49
//           0x005F9CC0(this, p);                       // __thiscall, ONE stack argument, `RET 4`; its result is dead (EAX is reloaded below)
//       n = (int32_t)[this+0x805D];                    // the count is RE-READ after every iteration (the callee may change it)
//       ++i;
//   } while (i < n);                                   // signed
//   return n;
// Callers: vtable slots (0x006617C8 ...) and the `jmp [eax+0x98]` of FUN_005ecff0. Convention from the asm (ECX = this, plain RET, no stack argument).
// Verified in the function lab (tests/lab/FUN_005ece00.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005ece00(void* self, void* /*edx*/) {
    int32_t n = h2::rd<int32_t>(self, 0x805D);
    if (n <= 0) return static_cast<uint32_t>(n);
    int32_t i = 0;
    do {
        const void* const arr = h2::rdp(self, 0x803D);
        const void* const e = h2::rdp(arr, static_cast<uintptr_t>(i) * 4u);
        if (e != nullptr) {
            const uint32_t p = h2::rd<uint32_t>(e, 0x49);
            if (p != 0u) h2::callThis<uint32_t>(0x005F9CC0, self, p);
        }
        n = h2::rd<int32_t>(self, 0x805D);
        ++i;
    } while (i < n);
    return static_cast<uint32_t>(n);
}

} // namespace h2::impl
