// FUN_004d7490 -- 0x004D7490 (penetrate.cpp) -- writer ("Save") of a penetrate object: clears flag 0x40 of this+0x08 and writes six fields to a ZSaveGame stream.
//
//   uint32_t __thiscall FUN_004d7490(void* this, void* stream);   // RET 4; EAX = (result of the LAST stream call & 0xFFFFFF00) | 1  (`mov al,1`)
//
//   this[8] &= ~0x40;
//   stream << (bool)this[0x72] (0x0042BE00, byte zero-extended) << this[0x73] << this[0x77] (int, 0x0042BDC0)
//          << (bool)this[0x7F] << (bool)this[0x80] (0x0042BE00) << (short)this[0x7D] (0x0042BD80, word zero-extended)
//   The stream operators (__thiscall on the stream, one stack argument, RET 4) write all of EAX (`mov eax,esi`).
// Verified in tests/lab/FUN_004d7490.cpp.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_004d7490(void* self, void* /*edx*/, void* stream) {
    h2::wr<uint32_t>(self, 0x08, h2::rd<uint32_t>(self, 0x08) & 0xFFFFFFBFu);
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0x72)));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x73));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x77));
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0x7F)));
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0x80)));
    const uint32_t r = h2::callThis<uint32_t>(0x0042BD80, stream, static_cast<uint32_t>(h2::rd<uint16_t>(self, 0x7D)));
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
