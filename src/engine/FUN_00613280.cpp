// FUN_00613280 -- 0x00613280 -- zbonemodifybase.cpp: hand out a free slot of a table of fixed-size records (or, with the flag set, return the record pointer of this+0x24 unless its byte +0x15 is set).
//
//   uint32_t __thiscall FUN_00613280(void* this, uint8_t flag);   // RET 4; the flag is the LOW BYTE of the stack argument (`mov al,[esp+4]`)
//
//   if (flag) { p = [this+0x24]; return [p+0x15] != 0 ? 0 : p; }                    // `setnz cl ; dec ecx ; and eax,ecx` (full EAX)
//   n = (int32)[this+0x1C]; if (n <= 0) return 0;                                    // `jle`
//   used = [this+0x28];                                                              // table of n dwords (in use / free)
//   for (i = 0; i < n; ++i) if (used[i] == 0) { used[i] = 1; return i * 0x1DF + [this+0x20]; }   // records of 0x1DF bytes
//   return 0;                                                                        // `xor eax,eax`: EAX is written on every path (the `mov al` is overwritten)
// pad 006132AD (3 bytes `lea ecx,[ecx]`, loop alignment) is not reproduced.
// Verified in the function lab (tests/lab/FUN_00613280.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00613280(void* self, void* /*edx*/, uint32_t a) {
    if (static_cast<uint8_t>(a) != 0) {
        const uint32_t p = h2::rd<uint32_t>(self, 0x24);
        const uint8_t b = h2::rd<uint8_t>(h2::rdp(self, 0x24), 0x15);
        return b != 0 ? 0u : p;
    }
    const int32_t n = h2::rd<int32_t>(self, 0x1C);
    if (n <= 0) return 0;
    void* const used = h2::rdp(self, 0x28);
    for (int32_t i = 0; i < n; ++i) {
        if (h2::rd<uint32_t>(used, 4u * static_cast<uint32_t>(i)) == 0) {
            h2::wr<uint32_t>(used, 4u * static_cast<uint32_t>(i), 1u);
            return static_cast<uint32_t>(i) * 0x1DFu + h2::rd<uint32_t>(self, 0x20);
        }
    }
    return 0;
}

} // namespace h2::impl
