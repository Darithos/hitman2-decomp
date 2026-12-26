// ZExtCharObj_create -- 0x004C04C0 -- factory of ZExtCharObj: allocate 0x128 bytes (through the engine allocator, with the caller's tag when given) and construct the object.
//
//   uint32_t __fastcall ZExtCharObj_create(uint32_t ecx, uint32_t edx, uint32_t a1, uint32_t a2);   // RET 8; the hook gets the caller's ECX and EDX in the first two parameters
//   (MSVC 6 original: `ZExtCharObj* ZExtCharObj_create(a1, a2)` reading ECX and EDX of the caller, which it forwards to the constructor)
//
//   p = a2 ? callCdecl(0x0043EE60, 0x128, a2) : callCdecl(0x0043EE00, 0x128);       // allocator (cdecl, caller pops): (size, tag) / (size)
//   if (!p) return 0;
//   callThis(0x004BB050, p, a1, ecx, edx);                          // ZExtCharObj::ZExtCharObj(a1, ecx, edx) (RET 0xC), result dead
//   *(uint32_t*)p = 0x006509E0;                                  // the derived class's vtable, stored AFTER the base constructor
//   return p;
//
// EAX AT THE RET: 0 when the allocation failed, else the new object (ESI = the allocation; `mov eax,esi` after the vtable store); the constructor's result is dead.
// ECX and EDX are NOT `this`/arguments of this function: the original keeps them in EDI/ESI and passes them on as the 2nd and 3rd constructor argument (pilot lesson 1: `edx` is a
// uint32_t). The MSVC 6 exception frame (push -1 / handler / fs:[0]) and its try-level stores are not reproduced (not observable). No globals are touched by this function itself.
// Verified in the function lab (tests/lab/ZExtCharObj_create.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline void* P(uint32_t a) { return reinterpret_cast<void*>(static_cast<uintptr_t>(a)); }
} // namespace

uint32_t __fastcall ZExtCharObj_create(uint32_t ecx, uint32_t edx, uint32_t a1, uint32_t a2) {
    const uint32_t p = a2 ? h2::callCdecl<uint32_t>(0x0043EE60, 0x128u, a2) : h2::callCdecl<uint32_t>(0x0043EE00, 0x128u);
    if (!p) return 0u;
    h2::callThis<uint32_t>(0x004BB050, P(p), a1, ecx, edx);
    h2::wr<uint32_t>(P(p), 0, 0x006509E0u);
    return p;
}

} // namespace h2::impl
