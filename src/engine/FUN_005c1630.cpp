// FUN_005c1630 -- 0x005C1630 -- dbread.cpp ("operator char*"): the typed-value reader of the database stream. this+0 is the READ CURSOR (a pointer into a record stream whose first byte
// is a type tag in its low 6 bits). The function returns a pointer to the value of the current item and advances the cursor past the item.
//
//   uint32_t __thiscall FUN_005c1630(void* this);        // plain RET, no stack argument (callers pass only ECX); EAX = the value pointer, in full (every exit does `mov eax,ebx`)
//
//   p = [this]; t = *p & 0x3F;
//   value = (t == 4 || t == 5) ? p + 1                                  // string item
//         : (t == 7)          ? ([p+1] == 4 ? 0 : p + 5)                // item with a length-4 empty marker
//         : 0x006A537C;                                              // any other tag: the address of a global (a constant empty value; only the address is returned)
//   advance the cursor by (t - 1) unsigned, > 10 = no advance (jump table 0x005C16B8 with 5 targets, byte map 0x005C16CC):
//     t-1 = 0 -> p + 9 ; t-1 = 1, 2, 7, 9, 10 -> p + 5 ; t-1 = 3, 4 -> p + strlen(p+1) + 2 (`repne scasb` over p+1) ; t-1 = 6, 8 -> p + [p+1] + 1 (length prefix) ; t-1 = 5 and t-1 > 10 -> none
//
// The loads of [p+1] are unaligned dwords (h2::rd). EAX is the value pointer on every path (`mov eax,ebx`), a full write. No calls, no globals read.
// Verified in the function lab (tests/lab/FUN_005c1630.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005c1630(void* self, void* /*edx*/) {
    const uint8_t* p = static_cast<const uint8_t*>(h2::rdp(self, 0));
    const uint32_t b = p[0];
    const uint32_t t = b & 0x3Fu;
    uint32_t value;
    if (t == 5u || t == 4u) {
        value = reinterpret_cast<uint32_t>(p) + 1u;
    } else if (t == 7u) {
        value = (h2::rd<uint32_t>(p, 1) == 4u) ? 0u : reinterpret_cast<uint32_t>(p) + 5u;
    } else {
        value = 0x006A537Cu;
    }
    const uint32_t idx = t - 1u;
    if (idx <= 10u) {
        const uint32_t base = reinterpret_cast<uint32_t>(p);
        switch (idx) {
            case 0: h2::wr<uint32_t>(self, 0, base + 9u); break;
            case 1: case 2: case 7: case 9: case 10: h2::wr<uint32_t>(self, 0, base + 5u); break;
            case 3: case 4: {
                uint32_t n = 0;
                while (p[1 + n] != 0) ++n;                       // repne scasb from p+1 until the 0 byte
                h2::wr<uint32_t>(self, 0, base + n + 2u);
                break;
            }
            case 6: case 8: h2::wr<uint32_t>(self, 0, h2::rd<uint32_t>(p, 1) + base + 1u); break;
            default: break;                                      // idx 5: no advance
        }
    }
    return value;
}

} // namespace h2::impl
