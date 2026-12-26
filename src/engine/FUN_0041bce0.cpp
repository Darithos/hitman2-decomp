// FUN_0041bce0 -- 0x0041BCE0 -- enginedatabase.cpp: remove a record `elem` from the 20-byte record array (this+4, count this+0xA0C) by moving the LAST record into its place and re-linking the
// doubly linked list (next at +0x10, prev at +0xC; list head this+0xA04).
//
//   uint32_t __thiscall FUN_0041bce0(void* this, void* elem);   // RET 4; ECX read (`mov ebx,ecx`); EAX = see below
//
//   0x0041BCB0(this, elem);                                            // __thiscall (ECX = this passed on), RET 4: unlinks `elem`
//   n = --[this+0xA0C] ;
//   q = (int)(elem - this - 4) / 20 (the original's imul-by-0x66666667 / sar 3 / +sign sequence, signed) ;
//   if (q == n) return sign(q);                                       // EAX = the sign bit of q (`mov eax,edx ; shr eax,31`)
//   copy the 20 bytes at this+4+n*20 over *elem (`rep movsd`, ecx = 5, forward dword copy) ;
//   if ([elem+0xC]) [[elem+0xC]+0x10] = elem; else [this+0xA04] = elem;   // prev->next / head
//   p = [elem+0x10] ; if (p) [p+0xC] = elem ;                           // next->prev
//   return p;                                                          // EAX = [elem+0x10] (0 or a pointer)
//
// String op: `rep movsd` written as a forward 5-dword loop. Callee 0x0041BCB0 does not read ECX (stdcall-like) but the original passes `this` in ECX; the call keeps it.
// Verified in the function lab (tests/lab/FUN_0041bce0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0041bce0(void* self, void* /*edx*/, void* elem) {
    h2::callThis<uint32_t>(0x0041BCB0, self, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(elem)));
    const uint32_t n = h2::rd<uint32_t>(self, 0xA0C) - 1u;
    h2::wr<uint32_t>(self, 0xA0C, n);
    const int32_t diff = static_cast<int32_t>(reinterpret_cast<uintptr_t>(elem) - reinterpret_cast<uintptr_t>(self) - 4u);
    const int32_t hi = static_cast<int32_t>((static_cast<int64_t>(diff) * 0x66666667LL) >> 32);
    int32_t q = hi >> 3;
    const uint32_t sign = static_cast<uint32_t>(q) >> 31;
    q += static_cast<int32_t>(sign);
    if (static_cast<uint32_t>(q) == n) return sign;
    const uint8_t* const src = static_cast<const uint8_t*>(self) + 4u + n * 20u;
    for (uint32_t k = 0; k < 5; ++k) h2::wr<uint32_t>(elem, k * 4u, h2::rd<uint32_t>(src, k * 4u));
    void* const prev = h2::rdp(elem, 0xC);
    if (prev != nullptr) h2::wr<uint32_t>(prev, 0x10, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(elem)));
    else h2::wr<uint32_t>(self, 0xA04, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(elem)));
    void* const next = h2::rdp(elem, 0x10);
    if (next != nullptr) h2::wr<uint32_t>(next, 0xC, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(elem)));
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(next));
}

} // namespace h2::impl
