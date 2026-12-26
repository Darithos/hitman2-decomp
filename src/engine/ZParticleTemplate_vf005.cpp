// ZParticleTemplate vtable slot 5 -- 0x00446300 -- save: write the ZGEOM part to the save stream, then the dword at this+0xE8.
//
//   uint32_t __thiscall ZParticleTemplate_vf005(ZParticleTemplate* this, ZSaveGame* stream);        // RET 4; EAX = (r & 0xFFFFFF00) | 1, r = the result of the stream << call
//
// 1. callThis(0x0043BBF0, this, stream)                    (ZGEOM_vf005, RET 4; result ignored: overwritten by the load of this+0xE8)
// 2. r = callThis(0x0042BDC0, stream, this->0xE8)          (ZSaveGame::operator<<(int), RET 4; the field is read AFTER step 1; returns the stream: `mov eax,esi` is its last write, so it
//                                                           always writes the whole EAX)
// 3. `mov al,1` -- ONLY AL is written, so EAX = (r & 0xFFFFFF00) | 1 (in the game r is the stream pointer: EAX = (stream & ~0xFF) | 1). Callers get a full EAX, not a bool.
// Verified in the function lab (tests/lab/ZParticleTemplate_vf005.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZParticleTemplate_vf005(void* self, void* /*edx*/, void* stream) {
    h2::callThis<uint32_t>(0x0043BBF0, self, stream);
    const uint32_t r = h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, 0xE8));
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
