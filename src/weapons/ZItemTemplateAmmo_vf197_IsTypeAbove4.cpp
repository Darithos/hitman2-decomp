// ZItemTemplateAmmo vtable slot 197 -- 0x004787E0 -- IsTypeAbove4: the signed dword at +0x8C is >= 5.
// 
//   uint32_t __thiscall ZItemTemplateAmmo_vf197_IsTypeAbove4(ZItemTemplateAmmo* this);   // RET
//
// Verified in the function lab (tests/lab/ZItemTemplateAmmo_vf197_IsTypeAbove4.cpp). Not hooked into the game.
// Returns a FULL dword (0 or 1) like the original (which ends in mov/xor/sbb/inc eax): a `bool` return leaves junk in EAX bits 8..31 and callers that test EAX would take the
// wrong branch (tools/audit_bool.py).
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZItemTemplateAmmo_vf197_IsTypeAbove4(void* self, void* /*edx*/) {
    return rd<int32_t>(self, 0x8C) >= 5 ? 1u : 0u;
}

} // namespace h2::impl
