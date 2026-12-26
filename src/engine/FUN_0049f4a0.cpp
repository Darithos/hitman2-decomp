// FUN_0049f4a0 -- 0x0049F4A0 -- vtable method (slot 13 of the second class in the vtable block at 0x0064CF10): if the low word of a1 equals the word this->0x86, call vf127(1) on this->0x6E.
//
//   uint32_t __thiscall FUN_0049f4a0(void* this, uint32_t a1, uint32_t a2);   // RET 8; a2 is never read; EAX = 0 (xor eax,eax)
//
//   if ((uint16_t)a1 == *(uint16_t*)(this+0x86)) { o = this->0x6E; if (o != 0) o.vf127(1); }      // `mov ax,[esp+4]; cmp ax,[ecx+0x86]`: WORD compare; call [vt+0x1FC], one stack argument
//   return 0;                                                                                     // `xor eax,eax` before the RET: the whole EAX, so the vf127 result is not returned
//
// Verified in the function lab (tests/lab/FUN_0049f4a0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0049f4a0(void* self, void* /*edx*/, uint32_t a1, uint32_t /*a2*/) {
    if (static_cast<uint16_t>(a1) == h2::rd<uint16_t>(self, 0x86)) {
        void* const obj = h2::rdp(self, 0x6E);
        if (obj != nullptr) h2::vcall<uint32_t>(obj, 127, 1u);
    }
    return 0u;
}

} // namespace h2::impl
