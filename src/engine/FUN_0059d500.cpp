
// FUN_0059d500 -- 0x0059D500 -- timeslicing.h: resets the records of an array of this. n = word this+0x91, or word this+0x4F when the flag (low byte of a1) is non-zero; the array is the
// pointer this+0x93, element stride 0x15. For every element: unless (flag == 0 and the dword at +0xA already equals 0x47C35000 = 100000.0f) the record is reset:
// word +0 = 0, dword +0xA = 0x47C35000, byte +0x14 = 0, words +0x10, +0x12, +0xE = 0.
//
//   uint32_t __thiscall FUN_0059d500(void* this, uint32_t a1, uint32_t a2);   // RET 8; a2 is never read (the flag is read from the stack twice: `mov al,[esp+4]` and `cmp byte [esp+8],bl` after the push)
//   EAX AT THE RET: the element pointer after the loop (array + 0x15 * n), or the array pointer itself when n == 0 (it is loaded into EAX before the branch).
//
// pad 0059D52B(1 byte `nop`) and 0059D52C(4 bytes `lea esp,[esp]`): alignment filler before the loop body, executed once by the original, skipped here.
// Verified in the function lab (tests/lab/FUN_0059d500.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_0059d500(void* self, void* /*edx*/, uint32_t a1, uint32_t /*a2*/) {
    const uint8_t flag = static_cast<uint8_t>(a1);
    uint16_t n = h2::rd<uint16_t>(self, 0x91);
    if (flag != 0) n = h2::rd<uint16_t>(self, 0x4F);
    uint8_t* p = static_cast<uint8_t*>(h2::rdp(self, 0x93));
    if (n != 0) {
        uint32_t cnt = n;
        do {
            if (flag != 0 || h2::rd<uint32_t>(p, 0x0A) != 0x47C35000u) {
                h2::wr<uint16_t>(p, 0x00, 0);
                h2::wr<uint32_t>(p, 0x0A, 0x47C35000u);
                h2::wr<uint8_t>(p, 0x14, 0);
                h2::wr<uint16_t>(p, 0x10, 0);
                h2::wr<uint16_t>(p, 0x12, 0);
                h2::wr<uint16_t>(p, 0x0E, 0);
            }
            p += 0x15;
            --cnt;
        } while (cnt != 0);
    }
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p));
}

} // namespace h2::impl
