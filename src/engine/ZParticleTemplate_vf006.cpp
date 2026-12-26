// ZParticleTemplate vtable slot 6 -- 0x00446330 -- load: read the ZGEOM part from the load stream, then the dword at this+0xE8, then rebuild the derived state (0x00446360).
//
//   uint32_t __thiscall ZParticleTemplate_vf006(ZParticleTemplate* this, ZLoadGame* stream);        // RET 4; EAX = (r & 0xFFFFFF00) | 1, r = the result of the 0x00446360 call
//
// 1. callThis(0x0043BC30, this, stream)                    (ZGEOM_vf006, RET 4; result ignored)
// 2. callThis(0x0042BDE0, stream, &this->0xE8)             (ZLoadGame::operator>>(int*), RET 4; result ignored by the caller; it returns the stream, `mov eax,esi`)
// 3. r = callThis(0x00446360, this)                        (__thiscall, no stack args, plain RET: rebuilds a 128-entry table from this+0x58..; its last write to EAX is
//                                                           inside a loop that runs 128 times, so it always returns with a full EAX written)
// 4. `mov al,1` -- ONLY AL is written, so EAX = (r & 0xFFFFFF00) | 1: callers get a full EAX, not a bool.
// Verified in the function lab (tests/lab/ZParticleTemplate_vf006.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZParticleTemplate_vf006(void* self, void* /*edx*/, void* stream) {
    h2::callThis<uint32_t>(0x0043BC30, self, stream);
    h2::callThis<uint32_t>(0x0042BDE0, stream, static_cast<uint8_t*>(self) + 0xE8);
    const uint32_t r = h2::callThis<uint32_t>(0x00446360, self);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
