// ZWINDOWS::vf176 -- 0x004BD200 -- ask vf178 about the 20-byte record {?, a1, a2, a3, flag} and, in the limited case, try vf177 as a fallback.
//
//   uint32_t __thiscall ZWINDOWS_vf176(ZWINDOWS* this, int32_t a1, uint32_t a2, uint32_t a3, uint32_t d);   // RET 0x10; bool in AL
//
// uint32_t rec[5]; rec[1] = a1; rec[2] = a2; rec[3] = a3;                    // rec[0] and rec[4] are left unset (vf178 fills / tests them)
// r = this.vf178(&rec);
// if (d != 0 && a1 < 0x10000) {                                              // signed compare
//     if (r & 0xFF) return 1;
//     return this.vf177(&rec, d) & 0xFF ? 1 : 0;
// }
// return r;                                                                  // vf178's EAX, unchanged
// Verified in the function lab (tests/lab/ZWINDOWS_vf176.cpp). Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZWINDOWS_vf176(void* self, void* /*edx*/, int32_t a1, uint32_t a2, uint32_t a3, uint32_t d) {
    // The original's frame holds FIVE dwords here: the callee (vf178 -> vf71) tests and sets the dword at +0x10 (message byte 0x10). A 4-dword local let
    // the callee overwrite the stack cookie and the game died with a fast-fail (STATUS_STACK_BUFFER_OVERRUN) the first time this ran (2026-10-10). The
    // padding is generous on purpose; the original leaves rec[0] and rec[4] uninitialised (stack garbage), here they start as zero.
    uint32_t rec[8] = {};
    rec[1] = static_cast<uint32_t>(a1);
    rec[2] = a2;
    rec[3] = a3;
    const uint32_t r = h2::vcall<uint32_t>(self, 178, &rec[0]);
    if (d != 0 && a1 < 0x10000) {
        if ((r & 0xFFu) != 0) return 1;
        return h2::vcall<bool>(self, 177, &rec[0], d) ? 1u : 0u;
    }
    return r;
}

} // namespace h2::impl
