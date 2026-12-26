// ZHM2MovementGuide_Save -- 0x0052C3B0 -- Save(stream) of ZHM2MovementGuide (zhitman2movements.cpp; vtable-only, data xref 0x00659954): run the base Save 0x00459520, then write the five bytes
// this+0x48E, +0x48F, +0x498, +0x499, +0x49A (0x0042BE00, __thiscall on the stream, one stack argument = the byte zero-extended, RET 4) and the dword this+0x490 (0x0042BDC0, RET 4) to the stream.
//
//   uint32_t __thiscall ZHM2MovementGuide_Save(void* this, void* stream);    // RET 4; EAX = (r & 0xFFFFFF00) | 1, r = the result of the LAST stream write
//
//   0x00459520(this, stream);  0x0042BE00(stream, [this+0x48E]); ... (5 bytes) ... 0x0042BDC0(stream, [this+0x490]);
//   `mov al,1` replaces only AL: EAX bits 8..31 are the result of 0x0042BDC0, which is `mov eax,esi ; ret 4` (ends in `mov eax,this` = the stream, on its only path), so r is the stream pointer.
// The base Save's result is overwritten (xor eax,eax before the first byte read). Direct callees only, none writes a partial EAX.
// Verified in the function lab (tests/lab/ZHM2MovementGuide_Save.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZHM2MovementGuide_Save(void* self, void* /*edx*/, void* stream) {
    h2::callThis<uint32_t>(0x00459520, self, stream);
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0x48E)));
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0x48F)));
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0x498)));
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0x499)));
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0x49A)));
    const uint32_t r = h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x490));
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
