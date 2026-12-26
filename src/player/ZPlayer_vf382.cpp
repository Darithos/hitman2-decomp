// ZPlayer vtable slot 382 -- 0x0045F700 -- factory method: allocate a 0x244-byte sub-object with the default allocator (0x004DFA10) and construct it with 0x004583F0(this, 2).
//
//   uint32_t __thiscall ZPlayer_vf382(ZPlayer* this);        // plain RET; EAX = the constructor's result (the new object), or 0 when the allocation failed
//
// p = cdecl 0x004DFA10(0x244);                            // allocator, one stack argument (add esp,4)
// if (p) return thiscall 0x004583F0(p, this, 2);             // __thiscall, TWO stack args (RET 8): (this, 2); callee-EAX: ends in MOV EAX,ESI, single RET (verified) = p
// return 0;
// The original does not read EDX. The MSVC 6 C++ exception frame (push -1 / handler / fs:[0]) is NOT reproduced: it is not observable unless an exception propagates.
// Verified in the function lab (tests/lab/ZPlayer_vf382.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZPlayer_vf382(void* self, void* /*edx*/) {
    const uint32_t p = h2::callCdecl<uint32_t>(0x004DFA10, 0x244u);
    if (p == 0u) return 0u;
    return h2::callThis<uint32_t>(0x004583F0, reinterpret_cast<const void*>(static_cast<uintptr_t>(p)), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)), 2u);
}

} // namespace h2::impl
