// FUN_00576290 -- 0x00576290 -- (tracklnk_hm2_if.cpp) a script-interface handler: sets bit 0x20 of byte +0x7A3 of the object held at this+0x1C.
// Registered as a function pointer: `push 0x00576290 ; mov ecx,edi ; call 0x00570440` at 0x00570771 (one of a run of handler registrations). ECX is read first,
// `RET 4` with the stack argument never read:
//
//   uint32_t __thiscall FUN_00576290(void* this, uint32_t /*unused*/);
//
//   mov eax,[ecx+0x1C] ; or byte ptr [eax+0x7A3],0x20 ; ret 4        EAX = the object pointer [this+0x1C]
//
// Verified in tests/lab/FUN_00576290.cpp. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00576290(void* self, void* /*edx*/, uint32_t /*a1*/) {
    void* obj = h2::rdp(self, 0x1C);
    h2::wr<uint8_t>(obj, 0x7A3, (uint8_t)(h2::rd<uint8_t>(obj, 0x7A3) | 0x20u));
    return (uint32_t)(uintptr_t)obj;
}

} // namespace h2::impl
