// FUN_0040d7d0 -- 0x0040D7D0 -- resolve a 32-bit handle (18-bit index, 14-bit generation) to the object pointer stored in a global handle table; 0 when the generation is stale.
//
//   uint32_t __thiscall FUN_0040d7d0(uint32_t handle /* ECX */);       // RET (no stack arguments); callers: `mov ecx,eax; call 0x0040D7D0` (FreeEvents 0x0043E3E3, FUN_004268C0 0x00426992)
//
//   sys   = [0x006A8C58];                                              // a global POINTER (the handle manager), used unchecked
//   index = handle & 0x3FFFF;   gen = handle >> 18;
//   if ((sys->0x24)[index] >> 18 != gen) return 0;                      // `xor eax,eax`: EAX = 0 in full
//   return (sys->0x28)[index];                                           // the full dword
//
// EDX is overwritten (`mov edx,ecx`) before use: the entry EDX is irrelevant. EBX is saved and restored by the original (the reimplementation need not care).
// Order of reads: the global, sys+0x24, table1[index], then (only when the generations match) sys+0x28 and table2[index].
// Global read: 0x006A8C58 (pointer; the test gives it a mock block with two linked tables). Verified in the function lab (tests/lab/FUN_0040d7d0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_0040d7d0(uint32_t handle, void* /*edx*/) {
    const void* const sys = h2::gp(0x006A8C58);
    const uint32_t index = handle & 0x3FFFFu;
    const uint32_t gen = handle >> 0x12;
    const void* const tab1 = h2::rdp(sys, 0x24);
    const uint32_t entry = h2::rd<uint32_t>(tab1, index * 4u) >> 0x12;
    if (gen != entry) return 0u;
    const void* const tab2 = h2::rdp(sys, 0x28);
    return h2::rd<uint32_t>(tab2, index * 4u);
}

} // namespace h2::impl
