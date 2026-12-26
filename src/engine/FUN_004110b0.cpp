// FUN_004110b0 -- 0x004110B0 -- sysinputhaptics.cpp method: per-frame dispatch over the haptics effect records. The records (0x18 bytes each) start at this+8, their number is the dword at this+0x80.
// For each record i whose time field (record+4) is NOT above [g_pSysInterface + 0x14] and whose type (record+0) minus 1 is 0..8 (unsigned) the matching update method of this class is called
// with the record index: type 1 -> 0x00411280, 2 -> 0x00411310, 3 -> 0x004113A0, 4 -> 0x00411430, 5 -> 0x004114C0, 6 -> 0x00411550, 7 -> 0x00411610, 8 -> 0x004116A0, 9 -> 0x004113A0
// (jump table 0x00411154, 9 entries: `cmp eax,8 ; ja skip ; jmp [eax*4+0x411154]`; any other type calls nothing).
//
//   uint32_t __thiscall FUN_004110b0(void* this);        // plain RET, no stack argument; EAX = the record count as last read from this+0x80 (the loop-compare register), a signed int
//
//   n = this[0x80]; if (n <= 0) return n;                                   // `jle` signed
//   for (i = 0, rec = this+8; ; ) {
//       sys = [0x006A8C64] (re-read every iteration: it is the loop's jump target);  if (!(rec[4] > sys[0x14]) /* signed */) { t = rec[0] - 1; if (t <= 8) switch (t) { ... call(this, i) } }
//       n = this[0x80] (re-read after the calls); ++i; rec += 0x18; if (!(i < n)) return n;
//   }
// Each callee is `__thiscall` with one stack argument (RET 4, ECX = this); their results are ignored (EAX is reloaded from this+0x80 after every call). The jump table lives in .text and its
// targets are inside the ORIGINAL, so the switch is written as a C++ switch (rule R9 note: a table switch is not a computed tail jump).
// Global: g_pSysInterface 0x006A8C64 is a pointer global read through h2::gp (+0x14 an int).
// Verified in the function lab (tests/lab/FUN_004110b0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_004110b0(void* self, void* /*edx*/) {
    int32_t n = h2::rd<int32_t>(self, 0x80);
    if (n <= 0) return static_cast<uint32_t>(n);
    uint32_t rec = 8;
    for (int32_t i = 0;;) {
        void* const sys = h2::gp(0x006A8C64);
        const int32_t tm = h2::rd<int32_t>(self, rec + 4);
        if (!(tm > h2::rd<int32_t>(sys, 0x14))) {
            const uint32_t t = h2::rd<uint32_t>(self, rec) - 1u;
            if (t <= 8u) {
                switch (t) {
                    case 0: h2::callThis<uint32_t>(0x00411280, self, static_cast<uint32_t>(i)); break;
                    case 1: h2::callThis<uint32_t>(0x00411310, self, static_cast<uint32_t>(i)); break;
                    case 2: h2::callThis<uint32_t>(0x004113A0, self, static_cast<uint32_t>(i)); break;
                    case 3: h2::callThis<uint32_t>(0x00411430, self, static_cast<uint32_t>(i)); break;
                    case 4: h2::callThis<uint32_t>(0x004114C0, self, static_cast<uint32_t>(i)); break;
                    case 5: h2::callThis<uint32_t>(0x00411550, self, static_cast<uint32_t>(i)); break;
                    case 6: h2::callThis<uint32_t>(0x00411610, self, static_cast<uint32_t>(i)); break;
                    case 7: h2::callThis<uint32_t>(0x004116A0, self, static_cast<uint32_t>(i)); break;
                    default: h2::callThis<uint32_t>(0x004113A0, self, static_cast<uint32_t>(i)); break;   // case 8
                }
            }
        }
        n = h2::rd<int32_t>(self, 0x80);
        ++i;
        rec += 0x18;
        if (!(i < n)) return static_cast<uint32_t>(n);
    }
}

} // namespace h2::impl
