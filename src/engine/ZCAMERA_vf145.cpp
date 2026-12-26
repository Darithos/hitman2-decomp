// ZCAMERA vtable slot 145 -- 0x00430030 -- remove a value from the dword array at +0x20 (count at +0x28) by moving the last element into its slot.
//
//   bool __thiscall ZCAMERA_vf145(ZCAMERA* this, uint32_t value);            // RET 4, bool in AL
//
// Finds the first element equal to `value`; found: count -= 1, array[index] = array[new count], returns true. Not found (or empty): returns false.
// Verified in the function lab (tests/lab/ZCAMERA_vf145.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

bool __fastcall ZCAMERA_vf145(void* self, void* /*edx*/, uint32_t value) {
    const uint32_t count = rd<uint32_t>(self, 0x28);
    if (count == 0) return false;
    uint32_t i = 0;
    do {
        if (rd<uint32_t>(self, 0x20 + i * 4) == value) {
            const uint32_t last = count - 1;
            wr<uint32_t>(self, 0x28, last);
            wr<uint32_t>(self, 0x20 + i * 4, rd<uint32_t>(self, 0x20 + last * 4));
            return true;
        }
        ++i;
    } while (i != count);
    return false;
}

} // namespace h2::impl
