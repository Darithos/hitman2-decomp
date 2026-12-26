// ZLNKOBJ vtable slot 186 -- 0x005F13D0 -- stub returning 0 (also ZPlayer slot 369, ZCTRLIKLNKOBJ/ZIKLNKOBJ slots 186/187/241, ZLNKOBJ slot 187, ZBoid slots 186/187).
//
//   uint32_t __thiscall ZLNKOBJ_vf186(ZLNKOBJ* this, uint32_t a1);        // RET 4; EAX = 0 (all 32 bits: `xor eax,eax`)
//
// `xor eax,eax; ret 4`. Both arguments (this and a1) are ignored; EAX is fully written, so the result is a uint32_t 0 (never a bool).
// Verified in the function lab (tests/lab/ZLNKOBJ_vf186.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZLNKOBJ_vf186(void* /*self*/, void* /*edx*/, uint32_t /*a1*/) {
    return 0u;
}

} // namespace h2::impl
