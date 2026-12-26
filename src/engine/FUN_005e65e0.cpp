// FUN_005e65e0 -- 0x005E65E0 -- look a name up in the table object this->0x84 and store the resolved index in this->0x94: returns 0 (not found) or 1 in AL.
//
//   uint32_t __thiscall FUN_005e65e0(void* this, uint32_t key);      // RET 4 (one caller, 0x005DAB34, an unnamed block); EAX = see below
//
//   r = 0x005E9160(ECX = this->0x84, key, [this+0x12]) ;     // __thiscall, TWO stack arguments (RET 8; `push [this+0x12] ; push key`), EAX written in full on every path
//   if (r == -1) return 0xFFFFFF00 ;                         // `xor al,al` on EAX = -1: EAX = 0xFFFFFF00
//   v = 0x005E7880(ECX = this, r) ;                          // __thiscall, one stack argument (RET 4), EAX written in full on every path (first instruction of each path overwrites EAX)
//   [this+0x94] = v ;
//   return (v & 0xFFFFFF00) | 1 ;                            // `mov al,1`: only AL is written, bits 8..31 are those of v
//
// Callee-EAX: both callees overwrite EAX on every path (0x005E7880: `mov eax,..` before each ret / the handler call with EAX = handler; 0x005E9160 likewise, its paths end in
// `or eax,-1` / `mov eax,..` / the handler call), so no preload is needed; v reaches the return value.
// Verified in the function lab (tests/lab/FUN_005e65e0.cpp, both callees mocked). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005e65e0(void* self, void* /*edx*/, uint32_t key) {
    const uint32_t f = h2::rd<uint32_t>(self, 0x12);
    void* const table = h2::rdp(self, 0x84);
    const uint32_t r = h2::callThis<uint32_t>(0x005E9160, table, key, f);
    if (r == 0xFFFFFFFFu) return 0xFFFFFF00u;
    const uint32_t v = h2::callThis<uint32_t>(0x005E7880, self, r);
    h2::wr<uint32_t>(self, 0x94, v);
    return (v & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
