// CLevelControl63_Init -- 0x00501480 -- CLevelControl63::Init(ZBoxPrimitive* box, DBREAD& reader) (PS2 twin; vtable data reference 0x00656750): run the base-class Init 0x00506220, then read three
// dwords from the reader (0x005C1430, a script-value reader that returns an int) into this+0x275, this+0x279, this+0x27D. Returns the last value read.
//
//   uint32_t __thiscall CLevelControl63_Init(void* this, void* box, void* reader);   // RET 8; EAX = the third 0x005C1430 result (all of EAX; it is also stored at this+0x27D)
//
//   0x00506220(this, box, reader);                // __thiscall, two stack arguments (RET 8); its result is dead (overwritten by the next call)
//   this->dword[0x275] = 0x005C1430(reader);      // __thiscall on the READER (ECX = reader), no stack argument, plain RET
//   this->dword[0x279] = 0x005C1430(reader);
//   this->dword[0x27D] = r3 = 0x005C1430(reader);   return r3;
//
// Callee-EAX: 0x005C1430 ends `mov eax,edx` (or `mov eax,...`) on every path (a value from a switch on the record type): all of EAX, no preload needed. The result of 0x00506220 never reaches EAX.
// Verified in the function lab (tests/lab/CLevelControl63_Init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CLevelControl63_Init(void* self, void* /*edx*/, void* box, void* reader) {
    h2::callThis<uint32_t>(0x00506220, self, box, reader);
    const uint32_t r1 = h2::callThis<uint32_t>(0x005C1430, reader);
    h2::wr<uint32_t>(self, 0x275, r1);
    const uint32_t r2 = h2::callThis<uint32_t>(0x005C1430, reader);
    h2::wr<uint32_t>(self, 0x279, r2);
    const uint32_t r3 = h2::callThis<uint32_t>(0x005C1430, reader);
    h2::wr<uint32_t>(self, 0x27D, r3);
    return r3;
}

} // namespace h2::impl
