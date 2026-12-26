// ZLanguageVersion_create -- 0x0054A790 -- static factory: allocate 0x5C bytes (default allocator 0x0043EE00, or the tagged allocator 0x0043EE60 when the tag argument is non-zero),
// run the base constructor 0x0043EFB0 on it and then store the ZLanguageVersion vtable pointer 0x0065B988 at +0. EAX = the allocated object, or 0 when the allocation failed.
//
//   uint32_t __fastcall(uint32_t ecx, uint32_t edx, uint32_t a1, uint32_t a2);        // RET 8; the original reads ECX and EDX at entry (they are forwarded to the base constructor)
//   (MSVC 6 factory with two register arguments and two stack arguments)
//
// p = a2 ? cdecl 0x0043EE60(0x5C, a2) : cdecl 0x0043EE00(0x5C);
// if (!p) return 0;
// thiscall 0x0043EFB0(p, a1, ecx, edx);       // RET 12; its result is dead: the original overwrites EAX with `mov eax,esi` after storing the vtable
// [p + 0] = 0x0065B988;                       // stored AFTER the base constructor (a mock/real constructor may have written +0 itself)
// return p;
// Callee-EAX: nothing to preserve (EAX at the RET is ESI = the allocation result, not a callee's result).
// The MSVC 6 C++ exception frame of the original (push -1 / handler / fs:[0]) is NOT reproduced: it is not observable unless an exception propagates.
// Verified in the function lab (tests/lab/ZLanguageVersion_create.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZLanguageVersion_create(uint32_t ecx, uint32_t edx, uint32_t a1, uint32_t a2) {
    uint32_t p;
    if (a2 != 0u) {
        p = h2::callCdecl<uint32_t>(0x0043EE60, 0x5Cu, a2);
    } else {
        p = h2::callCdecl<uint32_t>(0x0043EE00, 0x5Cu);
    }
    if (p == 0u) return 0u;
    void* const obj = reinterpret_cast<void*>(static_cast<uintptr_t>(p));
    h2::callThis<uint32_t>(0x0043EFB0, obj, a1, ecx, edx);
    h2::wr<uint32_t>(obj, 0, 0x0065B988u);
    return p;
}

} // namespace h2::impl
