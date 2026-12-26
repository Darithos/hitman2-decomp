// FUN_00505c30 -- 0x00505C30 -- levelcontrol.cpp: look up a name in a table of 21 twelve-byte records starting at 0x006575F0 (first dword of each record = pointer to a NUL-terminated
// string): `this` (ECX) is the string to find. Returns the address of the record AFTER the match, 0x006575FC + 12 * index (21 entries examined at most; no match gives 0x006575FC + 252).
//
//   uint32_t __thiscall FUN_00505c30(const char* this);   // plain RET, no stack argument; EAX = 0x006575FC + 12 * i, fully written by `lea`
//
//   for (i = 0, off = 0; off < 0xFC; off += 12, ++i) { p = [0x006575F0 + off]; if (strcmp-equal(this, p)) break; }
//   return 0x006575FC + 12 * i;
//
// The original compares byte by byte (two bytes per loop turn, equal only when both strings end together); only equality matters (the sbb/sbb result is just tested for zero).
// The table is read with h2::g (constant image data, read-only). Verified in the function lab (tests/lab/FUN_00505c30.cpp). Not hooked into the game. Size 89.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00505c30(void* self, void* /*edx*/) {
    uint32_t i = 0;
    for (uint32_t off = 0; off < 0xFC; off += 0xC) {
        const uint8_t* a = static_cast<const uint8_t*>(self);
        const uint8_t* b = reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(h2::g<uint32_t>(0x006575F0 + off)));
        bool equal = false;
        for (;;) {
            const uint8_t ca = *a;
            if (ca != *b) break;
            if (ca == 0) { equal = true; break; }
            ++a;
            ++b;
        }
        if (equal) break;
        ++i;
    }
    return 0x006575FC + 12 * i;
}

} // namespace h2::impl
