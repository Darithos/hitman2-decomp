// ZCHAROBJ vtable slot 152 -- 0x004BB750 -- walk `count` UTF-8 code points of the string at this+0x9C and add up per-glyph widths and kerning from the font object at this+0x120.
//
//   int32_t __thiscall ZCHAROBJ_vf152(ZCHAROBJ* this, int32_t count);     // RET 4; EAX = the accumulated width (EBP)
//
// iter = this[0x9C];  sum = 0;  prev = 0;                       // iter is a 4-byte local (`char*`), its address is the ECX of the decoder
// for (i = 0; i < count; ++i) {                                 // count (the stack argument) is compared signed
//     cp = callThis(0x005B2410, &iter);                         // UTF-8 decoder: returns the next code point, advances iter; 0 = end of string
//     if (cp == 0) break;
//     glyph = font(this[0x120]).vf149(cp);                      // vtable +0x254
//     sum += (int8_t)glyph[0x10];                               // movsx byte
//     if (prev != 0) sum += font(this[0x120]).vf152(prev, cp);  // vtable +0x260; this[0x120] is RE-READ before every call
//     prev = cp;
// }
// return sum;
// 0x005B2410 writes all of EAX on every path (xor eax,eax or the computed code point); both virtual results are consumed, not returned.
// Verified in the function lab (tests/lab/ZCHAROBJ_vf152.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZCHAROBJ_vf152(void* self, void* /*edx*/, int32_t count) {
    uint32_t iter = rd<uint32_t>(self, 0x9C);       // the 4-byte local of the original (E-4)
    int32_t sum = 0;
    uint32_t prev = 0;
    int32_t i = 0;
    if (count > 0) {
        do {
            const uint32_t cp = h2::callThis<uint32_t>(0x005B2410, &iter);
            if (cp == 0) break;
            const void* g = h2::vcall<const void*>(rdp(self, 0x120), 149, cp);
            sum += (int32_t)(int8_t)rd<uint8_t>(g, 0x10);
            if (prev != 0) sum += (int32_t)h2::vcall<uint32_t>(rdp(self, 0x120), 152, prev, cp);
            ++i;
            prev = cp;
        } while (i < count);
    }
    return (uint32_t)sum;
}

} // namespace h2::impl
