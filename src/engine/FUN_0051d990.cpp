// FUN_0051d990 -- 0x0051D990 -- ZHITMAN2 getter (caller 0x0051D8EB in UseWeapon): is the pointer/dword at +0x1110 non-zero?
//
//   uint32_t __thiscall FUN_0051d990(void* this);        // plain RET, no stack argument; EAX = ([this+0x1110] & 0xFFFFFF00) | ([this+0x1110] != 0)
//
//   mov eax,[ecx+0x1110] ; test eax,eax ; setnz al ; ret
//
// EAX AT THE RET: EAX is loaded in full from the field and `setnz al` replaces only AL, so bits 8..31 are the field's own bits 8..31 (NOT 0). The field is not a flag: the caller reads AL
// only, but the hook must reproduce all of EAX. No dependence on the caller's EAX.
// Verified in the function lab (tests/lab/FUN_0051d990.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_0051d990(void* self, void* /*edx*/) {
    const uint32_t v = h2::rd<uint32_t>(self, 0x1110);
    return (v & 0xFFFFFF00u) | (v != 0u ? 1u : 0u);
}

} // namespace h2::impl
