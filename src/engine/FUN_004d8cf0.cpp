// FUN_004d8cf0 -- 0x004D8CF0 -- save-stream method (classinfo.h; listed in vtable data at 0x006539C8, same table as FUN_004d8ba0, no direct caller): clear bit 6
// (0x40) of this+8, then write the dwords this+0x76 and this+0x7A to the stream `s` with `operator<<` (0x0042BDC0). Returns with AL = 1.
//
//   uint32_t __thiscall FUN_004d8cf0(void* this, void* stream);   // RET 4; EAX = (EAX left by the last operator<<) with the low byte set to 1 (`mov al,1`)
//
//   w = [this+0x76];                       // read BEFORE the flags store (`mov eax,[esi+0x76]`)
//   [this+8] &= 0xFFFFFFBF;
//   0x0042BDC0(stream, w);                 // __thiscall (ECX = stream), one stack argument, RET 4; returns the stream (`mov eax,esi`)
//   0x0042BDC0(stream, [this+0x7A]);       // [this+0x7A] read after the first call
//   return (EAX of the last call & 0xFFFFFF00) | 1;
//
// R1: the final `mov al,1` leaves bits 8..31 as the second operator<< returned them (it writes all of EAX: `mov eax,esi`), so the result is `(callee EAX & 0xFFFFFF00) | 1`.
// Verified in the function lab (tests/lab/FUN_004d8cf0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_004d8cf0(void* self, void* /*edx*/, void* stream) {
    const uint32_t a = h2::rd<uint32_t>(self, 0x76);
    h2::wr<uint32_t>(self, 0x8, h2::rd<uint32_t>(self, 0x8) & 0xFFFFFFBFu);
    h2::callThis<uint32_t>(0x0042BDC0, stream, a);
    const uint32_t r = h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x7A));
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
