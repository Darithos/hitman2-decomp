// FUN_0040eab0 -- 0x0040EAB0 -- vtable stub (slot 50 of the classes with vtables 0x0063B920 / 0x0063BA40): construct a string object at `out` from the C string `src`
// (0x005B2980 = the string copy-constructor, __thiscall, RET 4) and return `out`.
//
//   void* __thiscall FUN_0040eab0(void* this /*ignored*/, void* out, const char* src);   // RET 8; EAX = out (`mov eax,esi`)
//
// ECX (this) is never read: the original pushes ECX only to reserve a 4-byte local, zeroes it (`mov [esp+8],0`; a dead store, no callee reads it: 0x005B2980 reads
// [esp+4] = its argument only) and loads the two stack arguments. 0x005B2980 is called with ECX = out and one stack argument (src).
// Callee-EAX: not applicable, the original ends in `mov eax,esi` (all of EAX = out).
// Verified in the function lab (tests/lab/FUN_0040eab0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_0040eab0(void* /*self*/, void* /*edx*/, void* out, const char* src) {
    h2::callThis<uint32_t>(0x005B2980, out, src);
    return out;
}

} // namespace h2::impl
