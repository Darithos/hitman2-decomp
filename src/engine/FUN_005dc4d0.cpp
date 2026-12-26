// FUN_005dc4d0 -- 0x005DC4D0 -- signed integer divide-assign for the script value cell: [this] = [this] / *a1; returns the quotient.
//
//   uint32_t __thiscall FUN_005dc4d0(void* this, const int32_t* a1);   // RET 4; caller 0x005DB61C (`mov ecx,eax ; call`)
//
//   eax = [this] ; esi = a1 ; cdq ; idiv dword ptr [esi] ;           // signed 32-bit division: [a1] == 0 or INT_MIN / -1 raises a hardware exception (#DE) in the original and in this code (plain `/`)
//   [this] = eax (the quotient) ; return eax ;                       // EDX (the remainder) is dropped; EAX is the full quotient
//
// The type tag at +4 is not checked. Order: [this] is read first, then *a1, then [this] is written. Verified in the function lab (tests/lab/FUN_005dc4d0.cpp; the divide-fault inputs are NOT
// driven: they crash the original). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005dc4d0(void* self, void* /*edx*/, uint32_t a1) {
    const void* const p = reinterpret_cast<const void*>(static_cast<uintptr_t>(a1));
    const int32_t num = h2::rd<int32_t>(self, 0);
    const int32_t den = h2::rd<int32_t>(p, 0);
    const int32_t q = num / den;
    h2::wr<int32_t>(self, 0, q);
    return static_cast<uint32_t>(q);
}

} // namespace h2::impl
