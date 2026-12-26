// FUN_005e55e0 -- 0x005E55E0 -- double pointer getter: return ((this->0x24) ? (this->0x24)->0x24 : 0).
//
//   uint32_t __thiscall FUN_005e55e0(void* this);       // plain RET, no stack argument (callers 0x005E7BF7 / 0x005E7C07: `mov ecx,ebp ; call ; test eax,eax`)
//
//   p = [this+0x24] ; if (p == 0) return 0 ; return [p+0x24] ;        // EAX is written in full on both paths (`mov eax,[eax+0x24]` / `xor eax,eax`)
//
// Verified in the function lab (tests/lab/FUN_005e55e0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005e55e0(void* self, void* /*edx*/) {
    void* const p = h2::rdp(self, 0x24);
    if (p == nullptr) return 0u;
    return h2::rd<uint32_t>(p, 0x24);
}

} // namespace h2::impl
