// ZDistCheck_Find -- 0x00488590 -- linear search of a pointer in the entry table of a ZDistCheck: returns the index of the first entry equal to the argument, or -1.
// Callers: Add (0x00488DC8) and Remove (0x00488E3A), both `push value ; mov ecx,this ; call` with the callee popping the argument.
//
//   uint32_t __thiscall ZDistCheck_Find(void* this, uint32_t value);   // RET 4; EAX = the index (0 .. count) or 0xFFFFFFFF, all of EAX (`xor eax,eax` / `inc eax` / `or eax,-1`)
//
//   n = (int)(dword[this + 0x620] + 1);                   // `inc edx ; test edx,edx ; jle -1` : signed, so a count of 0x7FFFFFFF (n wraps negative) or -1, -2.. gives -1
//   for (i = 0; i < n; ++i)                                // the table starts at this + 4: entry i is dword[this + 4 + 4*i], so the scan covers entries 0..count (count + 1 of them)
//       if (dword[this + 4 + 4*i] == value) return i;
//   return -1;                                             // also when n <= 0 (the loop is not entered)
//
// Verified in the function lab (tests/lab/ZDistCheck_Find.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZDistCheck_Find(void* self, void* /*edx*/, uint32_t value) {
    const int32_t n = static_cast<int32_t>(h2::rd<uint32_t>(self, 0x620) + 1u);
    if (n > 0) {
        uint32_t i = 0;
        do {
            if (h2::rd<uint32_t>(self, 4u + 4u * i) == value) return i;
            ++i;
        } while (static_cast<int32_t>(i) < n);
    }
    return 0xFFFFFFFFu;
}

} // namespace h2::impl
