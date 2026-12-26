// ZPlayer vtable slot 347 -- 0x0045F020 -- remove a value from the dword array at +0x5B1 (count at +0x5AD) by moving the last element into its slot.
//
//   uint32_t __thiscall ZPlayer_vf347(ZPlayer* this, uint32_t value);        // RET 4
//
// Returns the index the value was found at (the first match), or the original count when it is absent (also 0 for an empty array). Found:
// count -= 1, array[index] = array[new count]. Verified in the function lab (tests/lab/ZPlayer_vf347.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZPlayer_vf347(void* self, void* /*edx*/, uint32_t value) {
    const uint32_t count = rd<uint32_t>(self, 0x5AD);
    if (count == 0) return 0;
    uint32_t i = 0;
    do {
        if (rd<uint32_t>(self, 0x5B1 + i * 4) == value) {
            const uint32_t last = rd<uint32_t>(self, 0x5AD) - 1;
            wr<uint32_t>(self, 0x5AD, last);
            wr<uint32_t>(self, 0x5B1 + i * 4, rd<uint32_t>(self, 0x5B1 + last * 4));
            return i;
        }
        ++i;
    } while (i != count);
    return count;
}

} // namespace h2::impl
