// CLevelControl01_Init -- 0x004F8FD0 -- CLevelControl01::Init(ZBoxPrimitive* box, DBREAD& reader) (c0_1.cpp): run the base-class Init 0x00506220, read two values from the reader into the
// sub-objects this+0x26C and this+0x318 (0x005C10C0 on the reader, one stack argument = destination), then read one dword (0x005C1430) into this+0x268 and set the byte this+0x267 = 1.
//
//   uint32_t __thiscall CLevelControl01_Init(void* this, void* box, void* reader);   // RET 8; EAX = the 0x005C1430 result (all of EAX)
//
//   0x00506220(this, box, reader);          // __thiscall, two stack arguments (RET 8); result dead
//   0x005C10C0(reader, this+0x26C);         // __thiscall on the READER, one stack argument (RET 4)
//   0x005C10C0(reader, this+0x318);
//   r = 0x005C1430(reader);                 // no stack argument, plain RET; writes all of EAX on every path (same callee as CLevelControl63_Init)
//   this->dword[0x268] = r;  this->byte[0x267] = 1;  return r;
//
// Verified in the function lab (tests/lab/CLevelControl01_Init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CLevelControl01_Init(void* self, void* /*edx*/, void* box, void* reader) {
    h2::callThis<uint32_t>(0x00506220, self, box, reader);
    h2::callThis<uint32_t>(0x005C10C0, reader, static_cast<uint8_t*>(self) + 0x26C);
    h2::callThis<uint32_t>(0x005C10C0, reader, static_cast<uint8_t*>(self) + 0x318);
    const uint32_t r = h2::callThis<uint32_t>(0x005C1430, reader);
    h2::wr<uint32_t>(self, 0x268, r);
    h2::wr<uint8_t>(self, 0x267, 1);
    return r;
}

} // namespace h2::impl
