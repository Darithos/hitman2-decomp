// ZHITMAN2_vf383 -- 0x005214B0 -- ZHITMAN2 virtual factory: allocate 0x49B bytes with 0x004DFA10 and, if that succeeded, construct the object with 0x0052C330(this, 5).
// EAX = the constructor's result (the new object, it ends in MOV EAX,ESI) or 0 when the allocation failed.
//
//   uint32_t __thiscall ZHITMAN2_vf383(ZHITMAN2* this);        // RET; EDX is unused
//
// p = cdecl 0x004DFA10(0x49B);                  // allocator (RET, the caller pops); only its zero/non-zero result is used
// if (p) return thiscall 0x0052C330(p, this, 5);    // RET 8; single RET preceded by MOV EAX,ESI (verified, no jump into the tail)
// return 0;
// The MSVC 6 C++ exception frame of the original (push -1 / handler / fs:[0]) is NOT reproduced: it is not observable unless an exception propagates.
// Verified in the function lab (tests/lab/ZHITMAN2_vf383.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZHITMAN2_vf383(void* self, void* /*edx*/) {
    const uint32_t p = h2::callCdecl<uint32_t>(0x004DFA10, 0x49Bu);
    if (p == 0u) return 0u;
    return h2::callThis<uint32_t>(0x0052C330, reinterpret_cast<const void*>(static_cast<uintptr_t>(p)), self, 5u);
}

} // namespace h2::impl
