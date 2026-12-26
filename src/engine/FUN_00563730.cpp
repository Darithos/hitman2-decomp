// FUN_00563730 -- 0x00563730 -- (zonscreendisplay.cpp; caller SetCrosshairEnable 0x0051C459: `mov ecx,eax ; call`, one pushed argument, the result is not used there): write 1 or 0 into the
// dword that the pointer stored at this+0x5A1 points to, depending on the low byte of the stack argument.
//
//   uint32_t __thiscall FUN_00563730(void* this, uint32_t flag);     // RET 4; EAX = see below
//
//   if ((uint8_t)flag != 0) { p = [this+0x5A1]; *p = 1; return p; }      // `mov eax,[ecx+0x5A1] ; mov [eax],1 ; ret 4`  : EAX = the pointer, all of EAX
//   else                    { p = [this+0x5A1]; *p = 0; return <caller's EAX with AL = 0>; }   // `mov ecx,[ecx+0x5A1] ; mov [ecx],0 ; ret 4` : AL is still the (zero) argument byte
//
// EAX AT THE RET: flag != 0 -> the pointer p (a full write). flag == 0 -> the only write is `mov al,[esp+4]` (AL = 0, tested zero), so bits 8..31 are the caller's EAX on entry:
// `entryEax` (the hook stub copies the caller's EAX into EDX for the functions whose second parameter is named `entryEax`), AL = 0. The pointer is not tested for null.
// Verified in the function lab (tests/lab/FUN_00563730.cpp), full EAX compared through lab::EaxThunk on both paths. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00563730(void* self, uint32_t entryEax, uint32_t flag) {
    if (static_cast<uint8_t>(flag) != 0u) {
        void* const p = h2::rdp(self, 0x5A1);
        h2::wr<uint32_t>(p, 0, 1u);
        return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p));
    }
    void* const p = h2::rdp(self, 0x5A1);
    h2::wr<uint32_t>(p, 0, 0u);
    return entryEax & 0xFFFFFF00u;
}

} // namespace h2::impl
