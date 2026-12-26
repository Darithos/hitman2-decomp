// FUN_00554f40 -- 0x00554F40 (saveinv.cpp, CSaveInventory family, unnamed) -- forward `a1` to 0x00554B50 together with a dword looked up in a global table indexed by `a2` (stride 8), return `a1`.
//
//   uint32_t __thiscall FUN_00554f40(void* this, uint32_t a1, uint32_t a2);   // RET 8; EAX = a1 (`mov eax,esi`, all of EAX)
//
//   t = *(uint32_t*)(0x00692E24 + a2 * 8);          // read BEFORE the call, one 4-byte read of the .data table (a2 is used as a 32-bit index: `[eax*8+0x692e24]`)
//   0x00554B50(this, a1, t);                        // __thiscall, RET 8 (two stack arguments: a1 pushed last-but-one, t pushed first), ECX = this passed straight through
//   return a1;
//
// Callers: Save (0x0055321B), FUN_0055ed60 (0x0055EE3A). ECX is not touched before the call, so this is a thiscall that hands its receiver on.
// The global table is declared by the test over the indices it drives (declared 8 * 16 bytes).
// Verified in the function lab (tests/lab/FUN_00554f40.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00554f40(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    const uint32_t t = h2::g<uint32_t>(0x00692E24u + a2 * 8u);
    h2::callThis<uint32_t>(0x00554B50, self, a1, t);
    return a1;
}

} // namespace h2::impl
