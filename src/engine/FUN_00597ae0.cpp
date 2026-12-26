// FUN_00597ae0 -- 0x00597AE0 -- movealongpath.cpp: advance the 5-state machine kept at this+0x39 of a move-along-path object (reached as the tail jump of CMoveAlongPath_FrameUpdate 0x00597200).
//
//   uint32_t __thiscall FUN_00597ae0(void* this);   // plain RET, no stack argument; EAX = the callee result / the state value as listed below, in full
//
//   s = this[0x39] ;                                                     // jump table 0x00597B40 (5 entries, unsigned `cmp eax,4 ; ja`)
//   case 0: r = 0x00597B60(this) ; if (AL(r) != 0) this[0x39] = 1 ; return r ;            // __thiscall, no stack arg, plain RET; it ends in `mov eax,1` / `xor eax,eax`
//   case 1: this[0x39] = 2 ; return 1 (= s) ;
//   case 2: r = 0x00597BC0(this) ; if (AL(r) != 0) this[0x39] = 3 ; return r ;            // __thiscall, plain RET; ends in `mov eax,1` / `xor eax,eax`
//   case 3: r = 0x00597BC0(this) ; if (AL(r) == 0) this[0x39] = 4 ; return r ;
//   case 4: this[0x39] = 0 ; return 4 (= s) ;
//   default (s > 4): return s ;
//
// EAX: the callees write ALL of EAX on every path (read: 0x00597B60 ends `mov eax,1` / `xor eax,eax`, 0x00597BC0 the same), the other paths return the state value loaded at entry (`mov eax,[esi+0x39]`
// and never overwritten), so a plain call keeps the result; the decisions test only AL of the result (the lab mocks return values with AL = 0 and non-zero upper bits too).
// Jump table: written as a C++ switch (the lab covers the original's `jmp [eax*4+0x597B40]`). Reached by a direct caller only through 0x00597200's tail jump (and 0x00597B60 is x87 code, FUN_00597b60).
// No globals. Verified in tests/lab/FUN_00597ae0.cpp. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00597ae0(void* self, void* /*edx*/) {
    const uint32_t s = h2::rd<uint32_t>(self, 0x39);
    uint32_t r;
    switch (s) {
        case 0:
            r = h2::callThis<uint32_t>(0x00597B60, self);
            if ((r & 0xFFu) != 0u) h2::wr<uint32_t>(self, 0x39, 1u);
            return r;
        case 1:
            h2::wr<uint32_t>(self, 0x39, 2u);
            return s;
        case 2:
            r = h2::callThis<uint32_t>(0x00597BC0, self);
            if ((r & 0xFFu) != 0u) h2::wr<uint32_t>(self, 0x39, 3u);
            return r;
        case 3:
            r = h2::callThis<uint32_t>(0x00597BC0, self);
            if ((r & 0xFFu) == 0u) h2::wr<uint32_t>(self, 0x39, 4u);
            return r;
        case 4:
            h2::wr<uint32_t>(self, 0x39, 0u);
            return s;
        default:
            return s;
    }
}

} // namespace h2::impl
