
// FUN_0059d4b0 -- 0x0059D4B0 -- timeslicing.h: clears two arrays of records of this.
//   array A: pointer this+0x59, element count (word) this+0x57, element stride 12: words at +2 and +10 of every element are set to 0;
//   array B: pointer this+0x53, element count (word) this+0x51, element stride 0x16 (22): the word at +2 of the first element, then every 0x16 bytes, is set to 0.
// The counts are re-read from the object at every loop test (as the original does; `cmp dx,word ptr [ecx+0x57]`).
//
//   uint32_t __thiscall FUN_0059d4b0(void* this);        // plain RET, no stack argument (ECX = this is read first)
//   EAX AT THE RET: the loop-2 index (xor eax,eax ; inc eax per element), so EAX = the final value of array B's counter = the element count (word, zero-extended; 0 when the count is 0).
//
// pad 0059D4BE(2 bytes `mov edi,edi`, alignment filler before the loop 1 body; executed once by the original on its first pass, skipped here).
// Verified in the function lab (tests/lab/FUN_0059d4b0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_0059d4b0(void* self, void* /*edx*/) {
    uint8_t* a = static_cast<uint8_t*>(h2::rdp(self, 0x59));
    uint16_t i = 0;
    if (h2::rd<uint16_t>(self, 0x57) > i) {
        a += 10;
        do {
            h2::wr<uint16_t>(a, static_cast<uintptr_t>(-8), 0);
            h2::wr<uint16_t>(a, 0, 0);
            a += 12;
            ++i;
        } while (i < h2::rd<uint16_t>(self, 0x57));
    }
    uint8_t* b = static_cast<uint8_t*>(h2::rdp(self, 0x53));
    uint32_t j = 0;
    if (h2::rd<uint16_t>(self, 0x51) > static_cast<uint16_t>(j)) {
        b += 2;                                  // `add edx,2` is outside the loop: the back branch targets the store
        do {
            h2::wr<uint16_t>(b, 0, 0);
            b += 0x16;
            ++j;
        } while (static_cast<uint16_t>(j) < h2::rd<uint16_t>(self, 0x51));
    }
    return j;
}

} // namespace h2::impl
