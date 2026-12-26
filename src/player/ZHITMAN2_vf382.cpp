// ZHITMAN2 vtable slot 382 -- 0x005213D0 -- factory of a sub-object: allocate 0x378 bytes with 0x004DFA10 and, when the allocation succeeded, construct the object with 0x0052A350
// (this = the block, arguments (this-of-ZHITMAN2, 2)). EAX = the constructor's result (it ends in MOV EAX,ESI = the new object) or 0 when the allocation failed.
//
//   uint32_t __thiscall ZHITMAN2_vf382(ZHITMAN2* this);        // plain RET; EAX = see above
//
// p = cdecl 0x004DFA10(0x378);
// if (p) return thiscall 0x0052A350(p, this, 2);            // RET 8; the callee writes EAX = ESI on its only path (verified in the asm)
// return 0;
// The MSVC 6 C++ exception frame of the original (push -1 / handler / fs:[0]) is NOT reproduced: not observable unless an exception propagates.
// Verified in the function lab (tests/lab/ZHITMAN2_vf382.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZHITMAN2_vf382(void* self, void* /*edx*/) {
    const uint32_t p = h2::callCdecl<uint32_t>(0x004DFA10, 0x378u);
    if (p == 0u) return 0u;
    return h2::callThis<uint32_t>(0x0052A350, reinterpret_cast<const void*>(static_cast<uintptr_t>(p)), reinterpret_cast<uint32_t>(self), 2u);
}

} // namespace h2::impl
