// ZConditionList vtable slot 155 -- 0x0046DDC0 -- clear the first record whose key equals the argument.
//
//   uint32_t __thiscall ZConditionList_vf155(ZConditionList* this, uint32_t key);   // RET 4; callers use the EAX it leaves (see below)
//
// EAX at return: count <= 0 -> 0;  no record matches -> count (the loop index when it ran out);  a record i matched -> the 32-bit address of that
// record's +0x04 dword, i.e. (this->+0x5A, re-read after the key store) + i*16 + 4 (also when the self-alias guard below skips the store).
//
// The records are 16 bytes each: count (signed) at this->+0x56, base pointer at this->+0x5A, key dword at +0x0C of each record. For the first
// record i with key == the argument: key = 0, then (with the base pointer read again) record[i]->+0x04 = 0.
// The original skips the second store when its address equals the address of its own stack slot for the argument (a degenerate self-alias guard that
// no real record can trigger); it is not reproduced. Verified in the function lab (tests/lab/ZConditionList_vf155.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZConditionList_vf155(void* self, void* /*edx*/, uint32_t key) {
    const int32_t count = rd<int32_t>(self, 0x56);
    if (count <= 0) return 0;
    uint8_t* base = static_cast<uint8_t*>(rdp(self, 0x5A));
    int32_t i = 0;
    do {
        if (rd<uint32_t>(base, static_cast<uintptr_t>(i) * 16 + 0xC) == key) {
            wr<uint32_t>(base, static_cast<uintptr_t>(i) * 16 + 0xC, 0);
            void* const base2 = rdp(self, 0x5A);
            wr<uint32_t>(base2, static_cast<uintptr_t>(i) * 16 + 0x4, 0);
            return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(base2) + static_cast<uintptr_t>(i) * 16 + 0x4);
        }
        ++i;
    } while (i < count);
    return static_cast<uint32_t>(i);
}

} // namespace h2::impl
