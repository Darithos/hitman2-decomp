// FUN_005f9b50 -- 0x005F9B50 -- vtable method (data xrefs 0x00661770, 0x00661B98, 0x00661D18, 0x00661E90, 0x00662218): ([a+0x24] / [a+0xC]) / [a+0x1C], unsigned, where `a` is the STACK argument.
//
//   uint32_t __stdcall FUN_005f9b50(void* a);        // RET 4; `this` (ECX) is overwritten first (`mov ecx,[esp+4]`) and never read: no receiver. EAX = the quotient (all of EAX)
//
//   return (rd(a, 0x24) / rd(a, 0xC)) / rd(a, 0x1C);  // two `xor edx,edx ; div`: a zero divisor raises #DE in the original and here alike (the lab never drives it)
//
// EDX is scratch (the original leaves the second remainder in it, nobody reads it). Verified in the function lab (tests/lab/FUN_005f9b50.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005f9b50(void* /*ecx*/, void* /*edx*/, void* a) {
    const uint32_t q1 = h2::rd<uint32_t>(a, 0x24) / h2::rd<uint32_t>(a, 0xC);
    return q1 / h2::rd<uint32_t>(a, 0x1C);
}

} // namespace h2::impl
