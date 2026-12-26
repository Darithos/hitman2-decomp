// FUN_004d77f0 -- 0x004D77F0 (projectilehit.cpp) -- writer ("Save") of a projectile-hit object: clears flag 0x40 of this+0x08 and writes seven fields to a ZSaveGame stream.
//
//   uint32_t __thiscall FUN_004d77f0(void* this, void* stream);   // RET 4; EAX = (result of the LAST stream call & 0xFFFFFF00) | 1  (`mov al,1`)
//
//   this[8] &= ~0x40;
//   stream << (bool)this[0x72] (0x0042BE00, byte zero-extended) << this[0x73] << this[0x77] (int, 0x0042BDC0)
//          << (bool)this[0x83] << (bool)this[0x84] (0x0042BE00) << (short)this[0x81] (0x0042BD80, word) << this[0x7B] (0x0042BDC0)
//   The stream operators (__thiscall on the stream, one stack argument, RET 4) write all of EAX (`mov eax,esi`).
// Verified in tests/lab/FUN_004d77f0.cpp.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_004d77f0(void* self, void* /*edx*/, void* stream) {
    h2::wr<uint32_t>(self, 0x08, h2::rd<uint32_t>(self, 0x08) & 0xFFFFFFBFu);
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0x72)));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x73));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x77));
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0x83)));
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0x84)));
    h2::callThis<uint32_t>(0x0042BD80, stream, static_cast<uint32_t>(h2::rd<uint16_t>(self, 0x81)));
    const uint32_t r = h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x7B));
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
