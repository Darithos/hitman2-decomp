// FUN_005e6990 -- 0x005E6990 -- scriptvm.cpp: tell `obj` how many records follow (virtual call), then run 0x005EAC60 on each 8-byte record of a counted array.
//
//   uint32_t __thiscall FUN_005e6990(void* this, void* obj, uint32_t a2, void* arr);   // RET 0xC; EAX = the array count [arr+8] as last loaded (0 when the array is empty)
//
//   obj.vf11([arr+8]) ;                                   // `call [eax+0x2c]`: slot 11 of obj's vtable (receiver class unknown: obj is an argument), one stack argument (the count), ECX = obj, result ignored
//   for (i = 0; i < [arr+8]; ++i) 0x005EAC60([arr] + i*8, obj, a2, this) ;      // thiscall, 3 stack arguments (RET 0xC), result ignored; [arr] and [arr+8] re-read each iteration
//   return [arr+8] ;
//
// The slot-11 result and the 0x005EAC60 results never reach EAX (EAX is reloaded from [arr+8] after every call), so no callee-EAX preload is needed. The vtable address cannot be named:
// obj is passed in by the caller. Verified in the function lab (tests/lab/FUN_005e6990.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::rdp;

uint32_t __fastcall FUN_005e6990(void* self, void* /*edx*/, void* obj, uint32_t a2, void* arr) {
    h2::vcall<uint32_t>(obj, 11, rd<uint32_t>(arr, 8));
    uint32_t n = rd<uint32_t>(arr, 8);
    uint32_t i = 0;
    if (n != 0u) {
        do {
            const uint32_t base = rd<uint32_t>(arr, 0);
            h2::callThis<uint32_t>(0x005EAC60, reinterpret_cast<const void*>(static_cast<uintptr_t>(base + i * 8u)), obj, a2, self);
            n = rd<uint32_t>(arr, 8);
            ++i;
        } while (i < n);
    }
    return n;
}

} // namespace h2::impl
