// ZAnimSequence_ReadInput -- 0x004B20E0 -- ZAnimSequence::ReadInput(DBREAD&) (zanimsequence.cpp): read the sequence's parameters from the script reader: three values passed on through the
// reader's 0x005C10C0 (the three pointers/values stored at this+0x74 / 0x78 / 0x7C), two ints (this+0x80 / 0x84), a word (this+0x72), a float (this+0x88, scaled afterwards by the .rdata
// constant at 0x00647C28) and a flag byte (this+0x8C).
//
//   uint32_t __thiscall ZAnimSequence_ReadInput(void* this, void* reader);      // RET 4; EAX = the result of 0x005C1330 with only AL replaced by (r != 0)
//
//   0x005C10C0(reader, [this+0x74]); 0x005C10C0(reader, [this+0x78]); 0x005C10C0(reader, [this+0x7C]);      // each value loaded right before its call (RET 4, thiscall on the reader)
//   [this+0x80] = 0x005C1430(reader);  [this+0x84] = 0x005C1430(reader);                                     // int reads, RET 0, all of EAX
//   word[this+0x72] = AX of 0x005C1530(reader);                                                               // word read, only AX stored
//   float[this+0x88] = 0x005C1240(reader);                                                                    // float in ST0, FSTP float
//   r = 0x005C1330(reader);                                                                                   // int read, all of EAX on every path (`mov eax,edx` before each ret)
//   FLD float [this+0x88] ; FMUL float [0x00647C28] ; FSTP float [this+0x88]     // x87 round trip through memory, kept as real instructions in an __asm block
//   byte[this+0x8C] = (r != 0);   return (r & 0xFFFFFF00) | (r != 0);           // `test eax,eax ; setnz al`
//
// Callees (RET n read from their asm): 0x005C10C0 RET 4, 0x005C1430 / 0x005C1530 / 0x005C1240 / 0x005C1330 plain RET (the reader's ECX only). No callee-EAX preload is needed: 0x005C1330 sets
// EAX on every path. PS2 twin not matched. The float from 0x005C1240 is taken as `float` from ST0 and stored with FSTP like the original; the scale stays an x87 sequence (rule: no float C++
// expression in place of fld / fmul).
// Verified in the function lab (tests/lab/ZAnimSequence_ReadInput.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZAnimSequence_ReadInput(void* self, void* /*edx*/, void* reader) {
    h2::callThis<uint32_t>(0x005C10C0, reader, h2::rd<uint32_t>(self, 0x74));
    h2::callThis<uint32_t>(0x005C10C0, reader, h2::rd<uint32_t>(self, 0x78));
    h2::callThis<uint32_t>(0x005C10C0, reader, h2::rd<uint32_t>(self, 0x7C));
    h2::wr<uint32_t>(self, 0x80, h2::callThis<uint32_t>(0x005C1430, reader));
    h2::wr<uint32_t>(self, 0x84, h2::callThis<uint32_t>(0x005C1430, reader));
    h2::wr<uint16_t>(self, 0x72, static_cast<uint16_t>(h2::callThis<uint32_t>(0x005C1530, reader)));
    h2::wr<float>(self, 0x88, h2::callThis<float>(0x005C1240, reader));
    const uint32_t r = h2::callThis<uint32_t>(0x005C1330, reader);
    uint8_t* const p = static_cast<uint8_t*>(self);
    __asm {
        mov   ecx, p
        fld   dword ptr [ecx + 0x88]
        fmul  dword ptr ds:[0x00647C28]
        fstp  dword ptr [ecx + 0x88]
    }
    const uint32_t nz = (r != 0u) ? 1u : 0u;
    h2::wr<uint8_t>(self, 0x8C, static_cast<uint8_t>(nz));
    return (r & 0xFFFFFF00u) | nz;
}

} // namespace h2::impl
