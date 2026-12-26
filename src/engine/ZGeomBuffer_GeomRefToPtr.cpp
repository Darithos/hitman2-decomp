// ZGeomBuffer_GeomRefToPtr -- 0x00428470 -- convert a geom reference to the geom's +0x54 member: look the reference up with 0x00428400 and read +0x54 of the result.
//
//   uint32_t __thiscall ZGeomBuffer_GeomRefToPtr(void* this, uint32_t ref);       // RET 4
//
//   g = 0x00428400(this, ref);              // __thiscall (ECX = this is passed on untouched), RET 4; writes all of EAX on every path (`xor eax,eax` / `mov eax,..` before each RET)
//   if (g == 0) return 0;                    // EAX = g = 0
//   return [g + 0x54];
//
// Only caller 0x00424333 (`call`, result read in EAX).
// Verified in the function lab (tests/lab/ZGeomBuffer_GeomRefToPtr.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZGeomBuffer_GeomRefToPtr(void* self, void* /*edx*/, uint32_t ref) {
    const uint32_t g = h2::callThis<uint32_t>(0x00428400, self, ref);
    if (g == 0u) return 0u;
    return h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(g)), 0x54);
}

} // namespace h2::impl
