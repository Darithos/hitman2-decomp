// ZHM2MovementGuide_Load -- 0x0052C430 -- Load(stream) of ZHM2MovementGuide (zhitman2movements.cpp; vtable-only, data xref 0x00659958): run the base Load 0x00459620, then read the bytes
// this+0x48E, +0x48F, +0x498, +0x499, +0x49A (0x0042BE20, __thiscall on the stream, one stack argument = the destination pointer, RET 4) and the dword this+0x490 (0x0042BDE0, RET 4).
//
//   uint32_t __thiscall ZHM2MovementGuide_Load(void* this, void* stream);    // RET 4; EAX = (r & 0xFFFFFF00) | 1, r = the result of the LAST read (0x0042BDE0)
//
//   0x00459620(this, stream) (result ignored);  0x0042BE20(stream, this+0x48E / +0x48F / +0x498 / +0x499 / +0x49A);  0x0042BDE0(stream, this+0x490).
//   `mov al,1` replaces only AL; bits 8..31 are the result of 0x0042BDE0 which is `mov eax,esi ; ret 4` (= the stream) on its only path.
// Verified in the function lab (tests/lab/ZHM2MovementGuide_Load.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZHM2MovementGuide_Load(void* self, void* /*edx*/, void* stream) {
    uint8_t* const p = static_cast<uint8_t*>(self);
    h2::callThis<uint32_t>(0x00459620, self, stream);
    h2::callThis<uint32_t>(0x0042BE20, stream, p + 0x48E);
    h2::callThis<uint32_t>(0x0042BE20, stream, p + 0x48F);
    h2::callThis<uint32_t>(0x0042BE20, stream, p + 0x498);
    h2::callThis<uint32_t>(0x0042BE20, stream, p + 0x499);
    h2::callThis<uint32_t>(0x0042BE20, stream, p + 0x49A);
    const uint32_t r = h2::callThis<uint32_t>(0x0042BDE0, stream, p + 0x490);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
