// ZGateLightSquareSpotMaster_create -- 0x00444A80 -- static factory: allocate 0x20 bytes (default allocator 0x0043EE00, or the tagged allocator 0x0043EE60 when the tag argument is non-zero)
// and, if the allocation succeeded, construct the object with ZGateLightSquareSpotMaster_ctor (0x00444450). EAX = the constructor's result (the object: the constructor ends in MOV EAX,ESI) or 0 when the allocation failed.
//
//   uint32_t __fastcall(uint32_t ecx, uint32_t edx, uint32_t a1, uint32_t a2);        // RET 8; the original reads ECX and EDX at entry (they are forwarded to the constructor)
//   (MSVC 6 factory with two register arguments and two stack arguments)
//
// p = a2 ? cdecl 0x0043EE60(0x20, a2) : cdecl 0x0043EE00(0x20);
// if (p) return thiscall 0x00444450(p, a1, ecx, edx);     // RET 12; the callee ends in MOV EAX,ESI (single RET, EAX = this)
// return 0;
// The MSVC 6 C++ exception frame of the original (push -1 / handler / fs:[0]) is NOT reproduced: it is not observable unless an exception propagates.
// Callee EAX: both allocators write EAX on every path (0x0043EE00 ends in MOV EAX,ESI; 0x0043EE60 returns the allocator vcall result), the constructor writes EAX = this on its only path.
// Verified in the function lab (tests/lab/ZGateLightSquareSpotMaster_create.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZGateLightSquareSpotMaster_create(uint32_t ecx, uint32_t edx, uint32_t a1, uint32_t a2) {
    uint32_t p;
    if (a2 != 0u) {
        p = h2::callCdecl<uint32_t>(0x0043EE60, 0x20u, a2);
    } else {
        p = h2::callCdecl<uint32_t>(0x0043EE00, 0x20u);
    }
    if (p == 0u) return 0u;
    return h2::callThis<uint32_t>(0x00444450, reinterpret_cast<const void*>(static_cast<uintptr_t>(p)), a1, ecx, edx);
}

} // namespace h2::impl
