// ZBloodSplatters_create -- 0x0044E160 -- static factory: allocate 0x638C bytes (default allocator 0x0043EE00, or the tagged allocator 0x0043EE60 when the tag argument is non-zero)
// and, if the allocation succeeded, construct the object with 0x0044D6F0. EAX = the constructor's result (the object) or 0 when the allocation failed.
//
//   uint32_t __fastcall(uint32_t ecx, uint32_t edx, uint32_t a1, uint32_t a2);        // RET 8; the original reads ECX and EDX at entry (they are forwarded to the constructor)
//   (Ghidra: __fastcall; MSVC 6 factory with two register arguments and two stack arguments)
//
// p = a2 ? cdecl 0x0043EE60(0x638C, a2) : cdecl 0x0043EE00(0x638C);
// if (p) return thiscall 0x0044D6F0(p, a1, ecx, edx);     // RET 12; the callee ends in MOV EAX,ESI (verified: single RET, EAX = this), so no callee-EAX preload is needed
// return 0;
// The MSVC 6 C++ exception frame of the original (push -1 / handler / fs:[0]) is NOT reproduced: it is not observable unless an exception propagates.
// Verified in the function lab (tests/lab/ZBloodSplatters_create.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZBloodSplatters_create(uint32_t ecx, uint32_t edx, uint32_t a1, uint32_t a2) {
    uint32_t p;
    if (a2 != 0u) {
        p = h2::callCdecl<uint32_t>(0x0043EE60, 0x638Cu, a2);
    } else {
        p = h2::callCdecl<uint32_t>(0x0043EE00, 0x638Cu);
    }
    if (p == 0u) return 0u;
    return h2::callThis<uint32_t>(0x0044D6F0, reinterpret_cast<const void*>(static_cast<uintptr_t>(p)), a1, ecx, edx);
}

} // namespace h2::impl
