// FUN_005b8610 -- 0x005B8610 -- iozip.cpp: for every index i below this.vf11() call vf7 of the object a1 with (this.vf15(i), this.vf16(i)).
//
//   uint32_t __thiscall FUN_005b8610(void* this, void* a1);      // RET 4; EAX = the count (this.vf11() result; 0 when it is 0), all of EAX
//
//   n = this.vf11() ;                                  // call [vt+0x2C], no stack argument
//   for (i = 0 ; i != n ; ++i) {                       // only entered when n != 0
//       r1 = this.vf16(i) ;                            // call [vt+0x40], one stack argument; vtable re-read from [this] every round; r1 is pushed right away (`push eax`)
//       r2 = this.vf15(i) ;                            // call [vt+0x3C], ONE stack argument (i): the class's slot 15 is RET 4 (0x005B9010); the r1 pushed before stays for vf7
//       a1.vf7(r2, r1) ;                               // call [[a1]+0x1C], TWO stack arguments (r2 last pushed = first), ECX = a1; the vtable of a1 is read at the top of the round
//   }
//   return n ;                                         // `mov eax,[esp+0x10]` (the saved n) after every round; n == 0: EAX = the vf11 result = 0
//
// Slots 11 / 16 / 15 / 7 are read as absolute vtable offsets of the objects' own vtables (no constructor store involved). The results of vf16 / vf15 feed arguments only; EAX of the
// function is the saved n, so no callee-EAX preload is needed for the return value (limit: a callee that returned without writing EAX would pass junk as an argument; the mocks write EAX).
// pad 0x005B862A (6 bytes `lea ebx,[ebx]`, alignment filler before the loop label, executed once, no effect): not reproduced.
// 2026-11-26 so/sp integration: the first reading took the calls as vf15(i, r1) / vf7(r2) (same total pops, so the lab passed); audit_mock_pops / audit_nested_args
// showed slot 15 of the receiver class pops 1: corrected to vf15(i) / vf7(r2, r1) and re-verified.
// Verified in the function lab (tests/lab/FUN_005b8610.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005b8610(void* self, void* /*edx*/, void* a1) {
    const uint32_t n = h2::vcall<uint32_t>(self, 11);
    if (n == 0) return 0u;
    for (uint32_t i = 0; i != n; ++i) {
        void* const vtA1 = h2::rdp(a1, 0);
        const uint32_t r1 = h2::vcall<uint32_t>(self, 16, i);
        const uint32_t r2 = h2::vcall<uint32_t>(self, 15, i);
        (void)vtA1;
        h2::vcall<uint32_t>(a1, 7, r2, r1);
    }
    return n;
}

} // namespace h2::impl
