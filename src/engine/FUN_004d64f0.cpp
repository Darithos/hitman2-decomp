// FUN_004d64f0 -- 0x004D64F0 (hm2lights.cpp) -- writer ("Save") of a light object: clears flag 0x40 of this+0x08, runs the base writer 0x004D5E80 and writes five more fields to a ZSaveGame stream.
//
//   uint32_t __thiscall FUN_004d64f0(void* this, void* stream);   // RET 4; EAX = (result of the LAST stream call & 0xFFFFFF00) | 1  (`mov al,1`)
//
//   this[8] &= ~0x40;
//   0x004D5E80(this, stream);                                      // __thiscall (ECX = this, never changed since the prologue), one stack argument, RET 4; result ignored
//   stream << this[0x81] << this[0x85] (int, 0x0042BDC0, unaligned) ; stream << (char*)this[0x89] (0x0042BF00) ; stream << (bool)this[0x8D] (0x0042BE00, byte) ; stream << (short)this[0x7D] (0x0042BD80, word)
//   The stream operators (__thiscall on the stream, one stack argument, RET 4) write all of EAX (`mov eax,esi`).
// Verified in tests/lab/FUN_004d64f0.cpp.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_004d64f0(void* self, void* /*edx*/, void* stream) {
    h2::wr<uint32_t>(self, 0x08, h2::rd<uint32_t>(self, 0x08) & 0xFFFFFFBFu);
    h2::callThis<uint32_t>(0x004D5E80, self, stream);
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x81));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x85));
    h2::callThis<uint32_t>(0x0042BF00, stream, h2::rd<uint32_t>(self, 0x89));
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0x8D)));
    const uint32_t r = h2::callThis<uint32_t>(0x0042BD80, stream, static_cast<uint32_t>(h2::rd<uint16_t>(self, 0x7D)));
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
