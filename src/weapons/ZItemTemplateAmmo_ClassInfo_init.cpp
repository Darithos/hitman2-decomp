// ZItemTemplateAmmo class-info registration -- 0x004725B0 -- fill the static ZClassInfo record of ZItemTemplateAmmo through the shared constructor 0x0042CE60.
//
//   ZClassInfo* __thiscall ZItemTemplateAmmo_ClassInfo_init(void);    // plain RET, no arguments; `this` (ECX) is loaded with the constant 0x006ABBCC by the function itself
//                                                                     // EAX = the result of 0x0042CE60 (that constructor returns its `this`, i.e. 0x006ABBCC)
//
// 0x0042CE60 is __thiscall with seven stack arguments (RET 0x1C), called with ECX = 0x006ABBCC and, in C order:
//   name 0x00687170 ("ZItemTemplateAmmo"), 0xB0 (stored at ClassInfo+0x18), parent name 0x0068714C ("ZItemTemplate"), 0x001007D5 (class id), 0, 0,
//   factory 0x0047A4A0 (ZItemTemplateAmmo_create)
// The caller of the original may read EAX, so the result of the last call is returned, not discarded.
// Verified in the function lab (tests/lab/ZItemTemplateAmmo_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZItemTemplateAmmo_ClassInfo_init(void* /*ecx unused*/, void* /*edx*/) {
    void* const info = reinterpret_cast<void*>(static_cast<uintptr_t>(0x006ABBCCu));
    return h2::callThis<uint32_t>(0x0042CE60, info, 0x00687170u, 0xB0u, 0x0068714Cu, 0x001007D5u, 0u, 0u, 0x0047A4A0u);
}

} // namespace h2::impl
