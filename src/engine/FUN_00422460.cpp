// FUN_00422460 -- 0x00422460 -- add two dwords read through pointers and store the sum: *dst = *a + *b.
//
//   void* __fastcall FUN_00422460(void* dst /*ECX*/, const void* a /*EDX*/, const void* b);    // RET 4: TRUE register convention, ECX and EDX are both INPUTS, one stack argument
//
//   x = *a ; x += *b ; *dst = x ; return dst ;      // EAX = dst (`mov eax,ecx` first, all of EAX); the reads come first, the store last (dst may alias a or b)
//
// Callers (~35 direct calls, e.g. AllocGeomCallEvent 0x0042236B): `lea edx,[local]; push edx(b); mov edx,[..](a); lea ecx,[local2](dst); call`.
// Verified in the function lab (tests/lab/FUN_00422460.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

void* __fastcall FUN_00422460(void* dst, const void* a, const void* b) {
    uint32_t x = h2::rd<uint32_t>(a, 0);
    x += h2::rd<uint32_t>(b, 0);
    h2::wr<uint32_t>(dst, 0, x);
    return dst;
}

} // namespace h2::impl
