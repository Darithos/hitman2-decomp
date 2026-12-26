// FUN_0040bd00 -- 0x0040BD00 -- linear search of a table of 12-byte records for the one whose dword at +4 equals `key`; returns base + index, or -1.
//
//   uint32_t __thiscall FUN_0040bd00(void* this, uint32_t key);      // RET 4; called from OverrideAction (0x00407EE4, 0x00407F91) with `push movzx word; mov ecx,obj`
//
//   count = this->0x0C;  base = this->0x08 (pointer to the records);  first = this->0x00;
//   for (i = 0; i != count; ++i)  if (*(uint32_t*)(base + 12*i + 4) == key) return first + i;     // do-while form: the compare of i with count comes after the first record
//   return 0xFFFFFFFF;                                                                              // `or eax,-1` (also when count == 0: that case never enters the loop)
//
// EAX is written in full on both exits (`mov eax,[ecx]; add eax,edx` / `or eax,-1`): returned as uint32_t. When count == 0 the table is not touched (base is not read either).
// Order of reads: count, then (only when count != 0) base, then the records one by one until the match.
// Verified in the function lab (tests/lab/FUN_0040bd00.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_0040bd00(void* self, void* /*edx*/, uint32_t key) {
    const uint32_t count = h2::rd<uint32_t>(self, 0x0C);
    if (count == 0) return 0xFFFFFFFFu;
    const uint8_t* const base = static_cast<const uint8_t*>(h2::rdp(self, 0x08));
    uint32_t i = 0;
    do {
        if (h2::rd<uint32_t>(base, 12u * i + 4u) == key) return h2::rd<uint32_t>(self, 0x00) + i;
        ++i;
    } while (i != count);
    return 0xFFFFFFFFu;
}

} // namespace h2::impl
