// CLevelControl23_Init -- 0x004FB7A0 -- CLevelControl23::Init(a1, reader) (c2_3.cpp): run the base init 0x00506220(this, a1, reader), read six dwords from `reader` with 0x005C1430 (a script-value
// reader, __thiscall on `reader`, no stack argument, plain RET; it advances the reader) into this+0x265, +0x269, +0x26D, +0x271, +0x275, +0x279, clear the byte this+0x27D. Returns the SIXTH read value.
//
//   uint32_t __thiscall CLevelControl23_Init(void* this, uint32_t a1, void* reader);    // RET 8
//
//   0x00506220(this, a1, reader);            // __thiscall, TWO stack arguments (RET 8); result dead
//   v1 = 0x005C1430(reader);  dword[this+0x265] = v1;  ...  v6 = 0x005C1430(reader);  dword[this+0x279] = v6;   // each store follows its call (the callee advances the reader)
//   byte[this+0x27D] = 0;  return v6;
// EAX: the result of the last 0x005C1430 call, untouched by the following stores (`mov [esi+0x279],eax ; mov byte [esi+0x27D],0`). 0x005C1430 writes EAX on every path (each exit ends with
// `mov eax,edx`, read from its asm), so a plain call is exact. Size 109. Verified in tests/lab/CLevelControl23_Init.cpp. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CLevelControl23_Init(void* self, void* /*edx*/, uint32_t a1, void* reader) {
    h2::callThis<uint32_t>(0x00506220, self, a1, reinterpret_cast<uint32_t>(reader));
    uint32_t v = h2::callThis<uint32_t>(0x005C1430, reader);
    h2::wr<uint32_t>(self, 0x265, v);
    v = h2::callThis<uint32_t>(0x005C1430, reader);
    h2::wr<uint32_t>(self, 0x269, v);
    v = h2::callThis<uint32_t>(0x005C1430, reader);
    h2::wr<uint32_t>(self, 0x26D, v);
    v = h2::callThis<uint32_t>(0x005C1430, reader);
    h2::wr<uint32_t>(self, 0x271, v);
    v = h2::callThis<uint32_t>(0x005C1430, reader);
    h2::wr<uint32_t>(self, 0x275, v);
    v = h2::callThis<uint32_t>(0x005C1430, reader);
    h2::wr<uint32_t>(self, 0x279, v);
    h2::wr<uint8_t>(self, 0x27D, 0);
    return v;
}

} // namespace h2::impl
