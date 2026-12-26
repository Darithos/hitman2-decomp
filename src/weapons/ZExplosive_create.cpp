// ZExplosive_create -- 0x005059A0 -- factory of ZExplosive: allocate 0x58 bytes (through the engine allocator, with the caller's tag when given) and construct the object.
//
//   uint32_t __fastcall ZExplosive_create(uint32_t ecx, uint32_t edx, uint32_t a1, uint32_t a2);   // RET 8; the hook gets the caller's ECX and EDX in the first two parameters
//   (MSVC 6 original: `ZExplosive* ZExplosive_create(a1, a2)` reading ECX and EDX of the caller, which it forwards to the constructor)
//
//   p = a2 ? callCdecl(0x0043EE60, 0x58, a2) : callCdecl(0x0043EE00, 0x58);       // allocator (cdecl, caller pops): (size, tag) / (size)
//   if (!p) return 0;
//   return callThis(0x00504220, p, a1, ecx, edx);                   // ZExplosive::ZExplosive(a1, ecx, edx) (RET 0xC); its result is EAX
//
// EAX AT THE RET: 0 when the allocation failed, else the result of the constructor 0x00504220 (the last call). Callee-EAX: that constructor writes all of EAX on every path (checked with the
// audit_callee_eax dataflow: no ret depends on the entry EAX; the original's EAX at the call is the allocation, = ECX).
// ECX and EDX are NOT `this`/arguments of this function: the original keeps them in EDI/ESI and passes them on as the 2nd and 3rd constructor argument (pilot lesson 1: `edx` is a
// uint32_t). The MSVC 6 exception frame (push -1 / handler / fs:[0]) and its try-level stores are not reproduced (not observable). No globals are touched by this function itself.
// Verified in the function lab (tests/lab/ZExplosive_create.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline void* P(uint32_t a) { return reinterpret_cast<void*>(static_cast<uintptr_t>(a)); }
} // namespace

uint32_t __fastcall ZExplosive_create(uint32_t ecx, uint32_t edx, uint32_t a1, uint32_t a2) {
    const uint32_t p = a2 ? h2::callCdecl<uint32_t>(0x0043EE60, 0x58u, a2) : h2::callCdecl<uint32_t>(0x0043EE00, 0x58u);
    if (!p) return 0u;
    return h2::callThis<uint32_t>(0x00504220, P(p), a1, ecx, edx);
}

} // namespace h2::impl
