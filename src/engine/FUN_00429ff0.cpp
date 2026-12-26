// FUN_00429ff0 -- 0x00429FF0 -- sum of three unaligned dwords of the object: [this+0x29] + [this+0x21] + [this+0x19] (vtable slots: data references 0x0063F614 and 0x0063F640, no direct caller).
//
//   uint32_t __thiscall FUN_00429ff0(void* this);                 // plain RET, no stack argument; ECX read first; EAX = the sum, all of EAX (wraps mod 2^32)
//
//   edx = [this+0x21]; eax = [this+0x29]; eax += edx; eax += [this+0x19]; return eax;      // EDX is clobbered
//
// Verified in the function lab (tests/lab/FUN_00429ff0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00429ff0(void* self, void* /*edx*/) {
    const uint32_t a = h2::rd<uint32_t>(self, 0x21);
    uint32_t r = h2::rd<uint32_t>(self, 0x29);
    r += a;
    r += h2::rd<uint32_t>(self, 0x19);
    return r;
}

} // namespace h2::impl
