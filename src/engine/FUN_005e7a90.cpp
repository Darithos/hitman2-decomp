// FUN_005e7a90 -- 0x005E7A90 -- SDL engine: length of a (begin, end) pair: `return [this+8] - [this+4]`.
//
//   uint32_t __thiscall FUN_005e7a90(void* this);       // plain RET, no stack argument (callers 0x005E8596, 0x005E870E, ... `lea ecx,[edx+0x58] ; call`)
//
// EAX at the RET: the difference, all of EAX. Verified in the function lab (tests/lab/FUN_005e7a90.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005e7a90(void* self, void* /*edx*/) {
    const uint32_t e = h2::rd<uint32_t>(self, 8);
    return e - h2::rd<uint32_t>(self, 4);
}

} // namespace h2::impl
