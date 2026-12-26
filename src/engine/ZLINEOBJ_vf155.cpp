// ZLINEOBJ::vf155 -- 0x004C0B90 -- feed a NUL-terminated text to vf154 up to `count` times (it advances the cursor) and add up the results.
//
//   int32_t __thiscall ZLINEOBJ_vf155(ZLINEOBJ* this, const char* text, uint32_t count);               // RET 8
//
// cursor = text;  sum = 0;  if (*cursor == 0) return 0;
// for (;;) { if (count-- == 0) break;  sum += this.vf154(&cursor);  if (*cursor == 0) break; }  return sum;
// (`cursor` is the original's argument slot on the stack; only its address is passed.) Verified in the function lab (tests/lab/ZLINEOBJ_vf155.cpp). Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

int32_t __fastcall ZLINEOBJ_vf155(void* self, void* /*edx*/, const void* text, uint32_t count) {
    const void* cursor = text;
    uint32_t sum = 0;
    if (rd<uint8_t>(cursor, 0) == 0) return 0;
    for (;;) {
        if (count-- == 0) break;
        sum += static_cast<uint32_t>(h2::vcall<int32_t>(self, 154, &cursor));
        if (rd<uint8_t>(cursor, 0) == 0) break;
    }
    return static_cast<int32_t>(sum);
}

} // namespace h2::impl
