// ZPlayer vtable slot 385 -- 0x0045F840 -- factory method: allocate a 0x1C-byte sub-object with the default allocator (0x004DFA10) and construct it with 0x0045B0F0(this, 1).
//
//   uint32_t __thiscall ZPlayer_vf385(ZPlayer* this);        // plain RET; EAX = the constructor's result (the new object), or 0 when the allocation failed
//
// p = cdecl 0x004DFA10(0x1C);                            // allocator, one stack argument (add esp,4)
// if (p) return thiscall 0x0045B0F0(p, this, 1);             // __thiscall, TWO stack args (RET 8): (this, 1); callee-EAX: ends in MOV EAX,ESI, single RET (verified) = p
// return 0;
// The original does not read EDX. The MSVC 6 C++ exception frame (push -1 / handler / fs:[0]) is NOT reproduced: it is not observable unless an exception propagates.
// Verified in the function lab (tests/lab/ZPlayer_vf385.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZPlayer_vf385(void* self, void* /*edx*/) {
    const uint32_t p = h2::callCdecl<uint32_t>(0x004DFA10, 0x1Cu);
    if (p == 0u) return 0u;
    return h2::callThis<uint32_t>(0x0045B0F0, reinterpret_cast<const void*>(static_cast<uintptr_t>(p)), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)), 1u);
}

} // namespace h2::impl
