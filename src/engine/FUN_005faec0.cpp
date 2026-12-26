// FUN_005faec0 -- 0x005FAEC0 -- vtable slot 4 of the class with vtable 0x00662264 (0x00662274); also the tail-jump target of FUN_005fb070 (0x005FB085): re-initialise the table of [this+0x17D]
// records of 0x5B bytes (back-pointer + two flag bytes in each) and clear the flag at +0x181.
//
//   uint32_t __thiscall FUN_005faec0(void* this);                    // plain RET, no stack argument; EAX = see below
//
//   n = [this+0x17D] ;                                    // signed
//   p = this + 0x4F ;
//   for (i = 0; i < n; ++i, p += 0x5B) {                  // n is RE-READ from memory every iteration (`mov esi,[ecx+0x17D]`)
//       [p+9] = 0 (byte) ;  [p] = this (dword) ;  [p-0x19] = 0 (byte) ;
//       n = [this+0x17D] ;
//   }
//   [this+0x181] = 0 (byte) ;
//
// EAX AT THE RET: n (the loaded count, <= 0) when the loop is skipped, else the final record pointer p = this + 0x4F + 0x5B*iterations (the registers are not touched after the loop).
// Verified in the function lab (tests/lab/FUN_005faec0.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005faec0(void* self, void* /*edx*/) {
    int32_t n = h2::rd<int32_t>(self, 0x17D);
    uint32_t eax = static_cast<uint32_t>(n);
    if (n > 0) {
        uint8_t* p = static_cast<uint8_t*>(self) + 0x4F;
        int32_t i = 0;
        do {
            h2::wr<uint8_t>(p, 9, 0u);
            h2::wr<uint32_t>(p, 0, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)));
            h2::wr<uint8_t>(p - 0x19, 0, 0u);
            n = h2::rd<int32_t>(self, 0x17D);
            ++i;
            p += 0x5B;
        } while (i < n);
        eax = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p));
    }
    h2::wr<uint8_t>(self, 0x181, 0u);
    return eax;
}

} // namespace h2::impl
