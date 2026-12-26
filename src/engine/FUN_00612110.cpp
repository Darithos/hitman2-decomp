// FUN_00612110 -- 0x00612110 -- ZCollisionBox helper: search a table of 0x48-byte records for the one whose first dword equals a2.
//
//   uint32_t __stdcall FUN_00612110(const void* a1, uint32_t a2);       // RET 8, no ECX (ECX is zeroed before it is used); EAX: see below
//
//   n = [a1]                                // record count (dword at offset 0 of the table)
//   eax = a2 ; if (n == 0) return a2;
//   p = a1; i = 0;
//   do { p += 0x48; eax = [p]; if (eax == a2) return eax /* = a2 */; ++i; } while (i != n);
//   return eax;                             // no match: the first dword of the LAST record (record n), which is != a2
//
// The record k (1-based) starts at a1 + 0x48 * k; the table header (count) occupies record 0. EAX AT THE RET: found -> a2; empty -> a2; not found -> the last record's first dword.
// Convention: __stdcall (RET 8, caller 0x0045E1C0 pushes two arguments); written as __fastcall(ecx, edx, a1, a2). ECX at the return (the loop index) is not a result: nothing returned in it.
// Verified in the function lab (tests/lab/FUN_00612110.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00612110(void* /*ecx*/, void* /*edx*/, const void* a1, uint32_t a2) {
    const uint32_t n = h2::rd<uint32_t>(a1, 0);
    uint32_t eax = a2;
    if (n == 0) return eax;
    const uint8_t* p = static_cast<const uint8_t*>(a1);
    uint32_t i = 0;
    do {
        p += 0x48;
        eax = h2::rd<uint32_t>(p, 0);
        if (eax == a2) return eax;
        ++i;
    } while (i != n);
    return eax;
}

} // namespace h2::impl
