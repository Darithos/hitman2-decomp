// ZHITMAN2 vtable slot 381 -- 0x00521360 -- factory of a sub-object: allocate 0x810 bytes with 0x004DFA10 and, when the allocation succeeded, construct the object with 0x005292B0
// (this = the block, arguments (this-of-ZHITMAN2, 3)). EAX = the constructor's result (it ends in MOV EAX,ESI = the new object) or 0 when the allocation failed.
//
//   uint32_t __thiscall ZHITMAN2_vf381(ZHITMAN2* this);        // plain RET; EAX = see above
//
// p = cdecl 0x004DFA10(0x810);
// if (p) return thiscall 0x005292B0(p, this, 3);            // RET 8; the callee writes EAX = ESI on its only path (verified in the asm)
// return 0;
// The MSVC 6 C++ exception frame of the original (push -1 / handler / fs:[0]) is NOT reproduced: not observable unless an exception propagates.
// Verified in the function lab (tests/lab/ZHITMAN2_vf381.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZHITMAN2_vf381(void* self, void* /*edx*/) {
    const uint32_t p = h2::callCdecl<uint32_t>(0x004DFA10, 0x810u);
    if (p == 0u) return 0u;
    return h2::callThis<uint32_t>(0x005292B0, reinterpret_cast<const void*>(static_cast<uintptr_t>(p)), reinterpret_cast<uint32_t>(self), 3u);
}

} // namespace h2::impl
