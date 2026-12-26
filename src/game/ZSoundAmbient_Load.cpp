// ZSoundAmbient_Load -- 0x004AA7B0 -- (soundcontrol.cpp) load the ambient-sound control from a stream (DBREAD-style stream object): clear flag bit 6 of this->0x08, then read
// two words, three dwords and four bytes into the object through the stream's helpers 0x0042BDA0 (word), 0x0042BDE0 (dword) and 0x0042BE20 (byte).
// Referenced only from the vtable slot at 0x0064DA64 (the ZSoundAmbient vtable stored at 0x0064DA58; slot 3), no direct caller.
//
//   uint32_t __thiscall ZSoundAmbient_Load(void* this, void* stream);   // RET 4; EAX = (r & 0xFFFFFF00) | 1, r = the result of the LAST helper call (0x0042BE20 at this+0x1F5)
//
//   [this+8] &= 0xFFFFFFBF;
//   0x0042BDA0(stream, this+0x82);  0x0042BDA0(stream, this+0x84);                    // __thiscall, ECX = stream, one stack argument, RET 4
//   0x0042BDE0(stream, this+0x1DE); 0x0042BDE0(stream, this+0x1E2); 0x0042BDE0(stream, this+0x1E6);
//   0x0042BE20(stream, this+0x1F2); 0x0042BE20(stream, this+0x1F3); 0x0042BE20(stream, this+0x1F4); 0x0042BE20(stream, this+0x1F5);
//
// Callee-EAX: all three helpers write all of EAX on their single path (`mov eax,esi` = the stream pointer, then `ret 4`), so a plain call is enough; the original ends in `mov al,1`
// (only AL is written), so bits 8..31 of EAX are the last helper's result.
// Verified in the function lab (tests/lab/ZSoundAmbient_Load.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZSoundAmbient_Load(void* self, void* /*edx*/, void* stream) {
    uint8_t* const p = static_cast<uint8_t*>(self);
    h2::wr<uint32_t>(self, 8, h2::rd<uint32_t>(self, 8) & 0xFFFFFFBFu);
    h2::callThis<uint32_t>(0x0042BDA0, stream, p + 0x82);
    h2::callThis<uint32_t>(0x0042BDA0, stream, p + 0x84);
    h2::callThis<uint32_t>(0x0042BDE0, stream, p + 0x1DE);
    h2::callThis<uint32_t>(0x0042BDE0, stream, p + 0x1E2);
    h2::callThis<uint32_t>(0x0042BDE0, stream, p + 0x1E6);
    h2::callThis<uint32_t>(0x0042BE20, stream, p + 0x1F2);
    h2::callThis<uint32_t>(0x0042BE20, stream, p + 0x1F3);
    h2::callThis<uint32_t>(0x0042BE20, stream, p + 0x1F4);
    const uint32_t r = h2::callThis<uint32_t>(0x0042BE20, stream, p + 0x1F5);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
