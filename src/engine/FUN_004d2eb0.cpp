// FUN_004d2eb0 -- 0x004D2EB0 (elevator.cpp) -- reader ("Load") counterpart of FUN_004d2e40: clears flag 0x40 of this+0x08 and reads seven fields from a ZLoadGame stream into the object.
//
//   uint32_t __thiscall FUN_004d2eb0(void* this, void* stream);   // RET 4; EAX = (result of the LAST stream call & 0xFFFFFF00) | 1  (`mov al,1`)
//
//   this[8] &= ~0x40;
//   stream >> (short*)(this+0x72) >> (short*)(this+0x74) >> (short*)(this+0x76)   (0x0042BDA0)
//          >> (int*)(this+0x78) >> (int*)(this+0x7C) >> (int*)(this+0x80)          (0x0042BDE0)
//          >> (char**)(this+0x84)                                                  (0x0042BFA0)
//   The stream operators (__thiscall on the stream, one stack argument = the destination address, RET 4) write all of EAX (`mov eax,esi`).
// Verified in tests/lab/FUN_004d2eb0.cpp.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_004d2eb0(void* self, void* /*edx*/, void* stream) {
    uint8_t* const o = static_cast<uint8_t*>(self);
    h2::wr<uint32_t>(self, 0x08, h2::rd<uint32_t>(self, 0x08) & 0xFFFFFFBFu);
    h2::callThis<uint32_t>(0x0042BDA0, stream, o + 0x72);
    h2::callThis<uint32_t>(0x0042BDA0, stream, o + 0x74);
    h2::callThis<uint32_t>(0x0042BDA0, stream, o + 0x76);
    h2::callThis<uint32_t>(0x0042BDE0, stream, o + 0x78);
    h2::callThis<uint32_t>(0x0042BDE0, stream, o + 0x7C);
    h2::callThis<uint32_t>(0x0042BDE0, stream, o + 0x80);
    const uint32_t r = h2::callThis<uint32_t>(0x0042BFA0, stream, o + 0x84);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
