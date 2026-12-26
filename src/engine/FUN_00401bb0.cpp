// FUN_00401bb0 -- 0x00401BB0 -- store the receiver value and a second value into a two-dword output pair and return the pair's address.
//
//   void* __thiscall FUN_00401bb0(uint32_t ecxValue /*ECX*/, void* out, uint32_t b);      // RET 8: two stack arguments; ECX is an INPUT VALUE (read, never dereferenced here)
//
//   out[0] = ECX;  out[1] = b;                                       // `mov [eax],ecx ; mov ecx,[esp+8] ; mov [eax+4],ecx`
//   return out;                                                      // EAX = the first stack argument (all of EAX)
//
// Only data references (vtable slots 0x0063B354, 0x0063B358, 0x0063B414, 0x0063B418, 0x0065F304, 0x0065F308): no direct caller. The value in ECX is stored as a raw dword.
// Verified in the function lab (tests/lab/FUN_00401bb0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

void* __fastcall FUN_00401bb0(uint32_t ecxValue, void* /*edx*/, void* out, uint32_t b) {
    h2::wr<uint32_t>(out, 0, ecxValue);
    h2::wr<uint32_t>(out, 4, b);
    return out;
}

} // namespace h2::impl
