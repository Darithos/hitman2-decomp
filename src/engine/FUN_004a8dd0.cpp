// FUN_004a8dd0 -- 0x004A8DD0 -- (soundcontrol.cpp) load an object of the soundcontrol family from a stream: clear flag bit 6 of this->0x08, then read two words, two bytes and seven dwords
// through the stream's helpers 0x0042BDA0 (word), 0x0042BE20 (byte) and 0x0042BDE0 (dword).
// Referenced only from vtable slots (0x0064D7AC and 0x0064D834: slot 3 of two class vtables), no direct caller.
//
//   uint32_t __thiscall FUN_004a8dd0(void* this, void* stream);   // RET 4; EAX = (r & 0xFFFFFF00) | 1, r = the result of the LAST helper call (0x0042BDE0 at this+0x90)
//
//   [this+8] &= 0xFFFFFFBF;
//   0x0042BDA0(stream, this+0x72); 0x0042BDA0(stream, this+0x74);
//   0x0042BE20(stream, this+0x76); 0x0042BE20(stream, this+0x77);
//   0x0042BDE0(stream, this+0x78 / 0x7C / 0x80 / 0x84 / 0x88 / 0x8C / 0x90);
//
// Callee-EAX: all three helpers write all of EAX on their single path (`mov eax,esi` = the stream pointer, then `ret 4`): a plain call is enough; the original ends in `mov al,1`.
// Verified in the function lab (tests/lab/FUN_004a8dd0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_004a8dd0(void* self, void* /*edx*/, void* stream) {
    uint8_t* const p = static_cast<uint8_t*>(self);
    h2::wr<uint32_t>(self, 8, h2::rd<uint32_t>(self, 8) & 0xFFFFFFBFu);
    h2::callThis<uint32_t>(0x0042BDA0, stream, p + 0x72);
    h2::callThis<uint32_t>(0x0042BDA0, stream, p + 0x74);
    h2::callThis<uint32_t>(0x0042BE20, stream, p + 0x76);
    h2::callThis<uint32_t>(0x0042BE20, stream, p + 0x77);
    h2::callThis<uint32_t>(0x0042BDE0, stream, p + 0x78);
    h2::callThis<uint32_t>(0x0042BDE0, stream, p + 0x7C);
    h2::callThis<uint32_t>(0x0042BDE0, stream, p + 0x80);
    h2::callThis<uint32_t>(0x0042BDE0, stream, p + 0x84);
    h2::callThis<uint32_t>(0x0042BDE0, stream, p + 0x88);
    h2::callThis<uint32_t>(0x0042BDE0, stream, p + 0x8C);
    const uint32_t r = h2::callThis<uint32_t>(0x0042BDE0, stream, p + 0x90);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
