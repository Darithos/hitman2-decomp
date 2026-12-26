// ZActor class-info registration -- 0x00463510 -- fill the static ZClassInfo record of ZActor through the shared constructor 0x0042CE60.
//
//   ZClassInfo* __thiscall ZActor_ClassInfo_init(void);               // plain RET, no arguments; `this` (ECX) is loaded with the constant 0x006AB780 by the function itself
//                                                                     // EAX = the result of 0x0042CE60 (that constructor returns its `this`, i.e. 0x006AB780)
//
// 0x0042CE60 is __thiscall with seven stack arguments (RET 0x1C), called with ECX = 0x006AB780 and, in C order:
//   name 0x00686618 ("ZActor"), 0x6CA (stored at ClassInfo+0x18), parent name 0x006860AC ("ZLNKWHANDS"), 0x002007D0 (class id), 0, 0, factory 0x0046ACC0 (ZActor_create)
// The caller of the original may read EAX, so the result of the last call is returned, not discarded.
// Verified in the function lab (tests/lab/ZActor_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZActor_ClassInfo_init(void* /*ecx unused*/, void* /*edx*/) {
    void* const info = reinterpret_cast<void*>(static_cast<uintptr_t>(0x006AB780u));
    return h2::callThis<uint32_t>(0x0042CE60, info, 0x00686618u, 0x6CAu, 0x006860ACu, 0x002007D0u, 0u, 0u, 0x0046ACC0u);
}

} // namespace h2::impl
