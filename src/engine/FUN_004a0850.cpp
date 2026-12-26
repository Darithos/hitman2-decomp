// FUN_004a0850 -- 0x004A0850 -- find the first record whose end (rec[0] + rec[1]) lies above a position: linear search through a table of record pointers.
// Direct caller: FUN_004a0890 0x004A0923 (`push ecx ; push edx ; mov ecx,ebx ; call`: the ECX push is the argument of the NEXT call 0x004A0E00, only the top one is this function's).
//
//   int __thiscall FUN_004a0850(void* this, int pos);      // RET 4; EAX = the index (all of EAX: `inc eax` / `lea eax,[esi-1]`)
//
//   n = *(int*)(this+0x96);                                  // number of records
//   if (n != 0) {
//     tbl = *(int**)(this+0xA6);                             // array of pointers to records { int a; int b; }, read only when n != 0
//     for (i = 0; ; ) {
//       r = tbl[i];
//       if (pos < r[1] + r[0]) return i;                     // signed compare (JL), the sum wraps in 32 bits
//       if (++i == n) break;                                 // a negative n never matches: the original then walks until a fault (not driven)
//     }
//   }
//   return n - 1;                                            // 0x004A0883: lea eax,[esi-1]  (n == 0 gives -1)
//
// The `lea esp,[esp]` in the middle (0x004A0869) is a 7-byte alignment nop that is executed on the way into the loop.
// Verified in the function lab (tests/lab/FUN_004a0850.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_004a0850(void* self, void* /*edx*/, int32_t pos) {
    const int32_t n = h2::rd<int32_t>(self, 0x96);
    int32_t i = 0;
    if (n != 0) {
        const uint8_t* tbl = static_cast<const uint8_t*>(h2::rdp(self, 0xA6));
        do {
            const void* rec = h2::rdp(tbl, 0);
            const uint32_t end = h2::rd<uint32_t>(rec, 4) + h2::rd<uint32_t>(rec, 0);
            if (pos < static_cast<int32_t>(end)) return static_cast<uint32_t>(i);
            ++i;
            tbl += 4;
        } while (i != n);
    }
    return static_cast<uint32_t>(n - 1);
}

} // namespace h2::impl
