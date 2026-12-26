// ZPlayer vtable slot 384 -- 0x0045F7E0 -- factory method: allocate a 0x21-byte sub-object with the default allocator (0x004DFA10) and construct it with 0x0045B040(this, 4).
//
//   uint32_t __thiscall ZPlayer_vf384(ZPlayer* this);        // plain RET; EAX = the constructor's result (the new object), or 0 when the allocation failed
//
// p = cdecl 0x004DFA10(0x21);                            // allocator, one stack argument (add esp,4)
// if (p) return thiscall 0x0045B040(p, this, 4);             // __thiscall, TWO stack args (RET 8): (this, 4); callee-EAX: ends in MOV EAX,ESI, single RET (verified) = p
// return 0;
// The original does not read EDX. The MSVC 6 C++ exception frame (push -1 / handler / fs:[0]) is NOT reproduced: it is not observable unless an exception propagates.
// Verified in the function lab (tests/lab/ZPlayer_vf384.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZPlayer_vf384(void* self, void* /*edx*/) {
    const uint32_t p = h2::callCdecl<uint32_t>(0x004DFA10, 0x21u);
    if (p == 0u) return 0u;
    return h2::callThis<uint32_t>(0x0045B040, reinterpret_cast<const void*>(static_cast<uintptr_t>(p)), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)), 4u);
}

} // namespace h2::impl
