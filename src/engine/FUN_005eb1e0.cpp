// FUN_005eb1e0 -- 0x005EB1E0 -- table getter: element a1 of the table at this+0x4B64, or 0 when the count at this+0x4B70 is zero.
//
//   uint32_t __thiscall FUN_005eb1e0(void* this, uint32_t a1);      // RET 4; vtable data reference only (0x00661640, slot 144 of the class at 0x00661400)
//
//   if (this->0x4B70 == 0) return 0;                                // `mov eax,[ecx+0x4B70] ; test eax,eax ; jnz` : EAX = 0 on this path (xor eax,eax)
//   return *(uint32_t*)(this + 0x4B64 + a1 * 4);                    // NOT bounds-checked: the index is used as given (32-bit address arithmetic)
// EAX AT THE RET: written in full on both paths, so no entryEax.
// Verified in the function lab (tests/lab/FUN_005eb1e0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005eb1e0(void* self, void* /*edx*/, uint32_t a1) {
    if (h2::rd<uint32_t>(self, 0x4B70) == 0u) return 0u;
    return h2::rd<uint32_t>(self, static_cast<uintptr_t>(0x4B64u + a1 * 4u));
}

} // namespace h2::impl
