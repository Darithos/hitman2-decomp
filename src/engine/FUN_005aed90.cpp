// FUN_005aed90 -- 0x005AED90 -- append a value to a block array and keep its running min/max (callers: 0x00426C21 FUN_00426B80, 0x0041CFC6 CalcAllMinMax; also a data reference 0x0065F08C).
//
//   uint32_t __thiscall FUN_005aed90(void* this, uint32_t a1, int32_t value);        // RET 8; EAX = the result of 0x005ADEC0 (below), all of EAX
//
//   if ([this+0x14] != 0) {                           // an element count: non-zero = the array already holds values
//       if ([this+0x20] < value) [this+0x20] = value ;            // max (signed compares: `cmp [esi+0x20],edi ; jge`)
//       if ([this+0x1C] > value) [this+0x1C] = value ;            // min (`cmp [esi+0x1C],edi ; jle`)
//   } else { [this+0x20] = value ; [this+0x1C] = value ; }
//   r = 0x005ADEC0(this, a1) ;                        // __thiscall, one stack argument (RET 4): appends a slot, returns a pointer just behind the new slot (`add eax,4`)
//   [r + [this+0x18]*4 - 8] = value ;                 // the field +0x18 is RE-READ after the call
//   return r ;
//
// EAX AT THE RET: the result of 0x005ADEC0, which writes EAX on its only path to `ret` (`add eax,4 ; ... ret 4`), so a plain call (no preload) is enough.
// Verified in the function lab (tests/lab/FUN_005aed90.cpp: 0x005ADEC0 mocked). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005aed90(void* self, void* /*edx*/, uint32_t a1, int32_t value) {
    if (h2::rd<uint32_t>(self, 0x14) != 0u) {
        if (h2::rd<int32_t>(self, 0x20) < value) h2::wr<int32_t>(self, 0x20, value);
        if (h2::rd<int32_t>(self, 0x1C) > value) h2::wr<int32_t>(self, 0x1C, value);
    } else {
        h2::wr<int32_t>(self, 0x20, value);
        h2::wr<int32_t>(self, 0x1C, value);
    }
    const uint32_t r = h2::callThis<uint32_t>(0x005ADEC0, self, a1);
    const uint32_t n = h2::rd<uint32_t>(self, 0x18);
    h2::wr<int32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(r + n * 4u - 8u)), 0, value);
    return r;
}

} // namespace h2::impl
