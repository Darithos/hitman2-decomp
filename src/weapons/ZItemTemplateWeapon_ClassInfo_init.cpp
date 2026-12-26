// ZItemTemplateWeapon class-info registration -- 0x00472550 -- fill the static ZClassInfo record of ZItemTemplateWeapon through the shared constructor 0x0042CE60.
//
//   ZClassInfo* __thiscall ZItemTemplateWeapon_ClassInfo_init(void);  // plain RET, no arguments; `this` (ECX) is loaded with the constant 0x006ABBFC by the function itself
//                                                                     // EAX = the result of 0x0042CE60 (that constructor returns its `this`, i.e. 0x006ABBFC)
//
// 0x0042CE60 is __thiscall with seven stack arguments (RET 0x1C), called with ECX = 0x006ABBFC and, in C order:
//   name 0x0068715C ("ZItemTemplateWeapon"), 0x12B (stored at ClassInfo+0x18), parent name 0x0068714C ("ZItemTemplate"), 0x001007D4 (class id), 0, 0,
//   factory 0x0047A3E0 (ZItemTemplateWeapon_create)
// The caller of the original may read EAX, so the result of the last call is returned, not discarded.
// Verified in the function lab (tests/lab/ZItemTemplateWeapon_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZItemTemplateWeapon_ClassInfo_init(void* /*ecx unused*/, void* /*edx*/) {
    void* const info = reinterpret_cast<void*>(static_cast<uintptr_t>(0x006ABBFCu));
    return h2::callThis<uint32_t>(0x0042CE60, info, 0x0068715Cu, 0x12Bu, 0x0068714Cu, 0x001007D4u, 0u, 0u, 0x0047A3E0u);
}

} // namespace h2::impl
