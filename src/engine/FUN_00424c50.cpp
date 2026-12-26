// FUN_00424c50 -- 0x00424C50 -- enginedatabase.cpp (module guess, census r1225): equality predicate of two dword keys: returns 1 when *a == *b, else 0.
//
//   uint32_t __stdcall FUN_00424c50(const uint32_t* a, const uint32_t* b);   // RET 8, no ECX read (ECX is overwritten with b); EAX = 0 or 1 in full
//
//   eax = *a - *b ; neg eax ; sbb eax,eax ; inc eax      // CF = (difference != 0): EAX = 1 when equal, 0 otherwise
//
// Referenced only from data (slots of the tables at 0x0063F4C0 and 0x0063F4D8, dword 0x0063F4EC): a callback in a function table, no direct caller. Convention
// from the bytes: ECX written before any read, both arguments read at [esp+4] / [esp+8], RET 8 = __stdcall, declared in the __fastcall form with unread ECX/EDX.
// Each pointer is read once, *a before *b, as in the original. ECX is left = b by the original (scratch register, not observable to a stdcall caller).
// Verified in the function lab (tests/lab/FUN_00424c50.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00424c50(void* /*ecx*/, void* /*edx*/, const uint32_t* a, const uint32_t* b) {
    const uint32_t va = h2::rd<uint32_t>(a, 0);
    const uint32_t vb = h2::rd<uint32_t>(b, 0);
    return (va == vb) ? 1u : 0u;
}

} // namespace h2::impl
