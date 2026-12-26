// FUN_005e8c90 -- 0x005E8C90 -- SDL engine getter: `return [this+0x94]`.
//
//   uint32_t __thiscall FUN_005e8c90(void* this);       // plain RET, no stack argument (callers 0x005D6C9F, 0x005E7739, 0x005DAA7E: `mov ecx,.. ; call`)
//
// EAX at the RET: the dword, all of EAX. Verified in the function lab (tests/lab/FUN_005e8c90.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005e8c90(void* self, void* /*edx*/) {
    return h2::rd<uint32_t>(self, 0x94);
}

} // namespace h2::impl
