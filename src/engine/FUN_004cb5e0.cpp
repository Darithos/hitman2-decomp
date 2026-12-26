// FUN_004cb5e0 -- 0x004CB5E0 (button.cpp) -- writer ("Save") of a button object: clears flag 0x40 of this+0x08 and writes six fields to a ZSaveGame stream.
//
//   uint32_t __thiscall FUN_004cb5e0(void* this, void* stream);   // RET 4; EAX = (result of the LAST stream call & 0xFFFFFF00) | 1  (`mov al,1`)
//
//   this[8] &= ~0x40;
//   stream << this[0x78] << this[0x7C] << this[0x80] (int, 0x0042BDC0) ; stream << (char*)this[0x84] (0x0042BF00) ; stream << this[0x88] (0x0042BDC0) ; stream << (uint16_t)this[0x74] (0x0042BD80, short)
//   The stream operators (__thiscall on the stream, one stack argument, RET 4) write all of EAX (`mov eax,esi`), so the upper 24 bits of the returned EAX are the last call's result.
//   Convention: __thiscall (ECX = this, reads ECX first), RET 4. No direct caller found by name; the stream operator pattern is the Save virtual.
// Verified in tests/lab/FUN_004cb5e0.cpp.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_004cb5e0(void* self, void* /*edx*/, void* stream) {
    h2::wr<uint32_t>(self, 0x08, h2::rd<uint32_t>(self, 0x08) & 0xFFFFFFBFu);
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x78));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x7C));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x80));
    h2::callThis<uint32_t>(0x0042BF00, stream, h2::rd<uint32_t>(self, 0x84));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x88));
    const uint32_t r = h2::callThis<uint32_t>(0x0042BD80, stream, static_cast<uint32_t>(h2::rd<uint16_t>(self, 0x74)));
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
