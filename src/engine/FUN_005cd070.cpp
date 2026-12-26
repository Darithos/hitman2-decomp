// FUN_005cd070 -- 0x005CD070 -- name lookup in a global table of 75 five-byte records (zrunmatposanim.cpp): record i = { byte value at 0x0069A268 + 5*i ; dword name pointer at 0x0069A269 + 5*i }.
// Compares the argument string against each record's name with 0x00619070 (a case-insensitive string compare, __cdecl, two stack arguments (argument, name), caller pops, 0 = equal) and
// returns the record's byte value for the first match, else 0 in the low byte.
//
//   uint32_t __stdcall FUN_005cd070(const char* name);       // RET 4, no ECX use (declared as __fastcall(ecx, edx, name) here)
//   EAX AT THE RET: match: the byte value only (EAX was 0 when the compare's result was tested, then `mov al,[..]`: bits 8..31 = 0); no match after 75 records: the LAST compare result with AL cleared
//   (`xor al,al`, bits 8..31 = those of that non-zero result).
//
// Globals (indexed table, read only): 0x0069A268 (byte value of record i) and 0x0069A269 (dword name pointer of record i), i * 5, 75 records (the loop ends at offset 0x177).
// Callee 0x00619070 (140 bytes, `movsx eax,al` / `sbb` paths): writes all of EAX on every path (mocked as a plain __cdecl function, result used as is).
// pad 0x005CD07B (1 byte `nop`) and 0x005CD07C (4 bytes `lea esp,[esp]`): loop alignment filler, executed once on the way into the loop; not reproduced in the C++ (reported).
// Verified in the function lab (tests/lab/FUN_005cd070.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005cd070(void* /*ecx*/, void* /*edx*/, const char* name) {
    uint32_t result = 0;
    uint32_t off = 0;                                                      // esi
    for (uint32_t index = 0;;) {                                           // edi
        const uint32_t entryName = h2::g<uint32_t>(0x0069A269u + off);
        result = h2::callCdecl<uint32_t>(0x00619070, name, entryName);     // push eax ; push ebx ; call ; add esp,8
        if (result == 0) return h2::g<uint8_t>(0x0069A268u + index * 5u);  // mov al,[edi+edi*4+0x69A268]  (EAX was 0)
        off += 5;
        ++index;
        if (off == 0x177u) break;
    }
    return result & 0xFFFFFF00u;                                           // xor al,al
}

} // namespace h2::impl
