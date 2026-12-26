// ZConditionList vtable slot 164 -- 0x0046F140 -- ordering predicate on two condition records ("is a6 sorted after a4").
//
//   bool __thiscall ZConditionList_vf164(ZConditionList* this, uint32_t a1, int32_t a2, int32_t a3, const void* a4, int32_t a5, const void* a6);   // RET 0x18, AL
//
// A = a4, B = a6 (records: float at +0x10, int32 at +0x04, float at +0x00). `this` and a1 are not used.
//   B.f != A.f (or unordered):  result = B.f > A.f                         (ordered greater-than only)
//   else a2 == a3: false;  else a2 == a5: true;
//   else A.i != B.i: result = A.i > B.i (signed);
//   else result = B.g < A.g                                                (ordered less-than only)
// Verified in the function lab (tests/lab/ZConditionList_vf164.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

bool __fastcall ZConditionList_vf164(void* /*self*/, void* /*edx*/, uint32_t /*a1*/, int32_t a2, int32_t a3, const void* a4, int32_t a5, const void* a6) {
    const float fa = rd<float>(a4, 0x10);
    const float fb = rd<float>(a6, 0x10);
    if (!(fb == fa)) return fb > fa;
    if (a2 == a3) return false;
    if (a2 == a5) return true;
    const int32_t ia = rd<int32_t>(a4, 0x4);
    const int32_t ib = rd<int32_t>(a6, 0x4);
    if (ia != ib) return ia > ib;
    const float gb = rd<float>(a6, 0x0);
    const float ga = rd<float>(a4, 0x0);
    return gb < ga;
}

} // namespace h2::impl
