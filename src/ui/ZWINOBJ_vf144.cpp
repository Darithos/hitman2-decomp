// ZWINOBJ_vf144 -- 0x004BBEE0 -- returns the dword at this+0x20 (unaligned allowed).
//
//   uint32_t __thiscall ZWINOBJ_vf144(void* this);   // RET
//
// EAX at the RET: the whole EAX is written (`mov eax,[ecx+0x20]`): the loaded dword.
// Verified in the function lab (tests/lab/ZWINOBJ_vf144.cpp). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZWINOBJ_vf144(void* self, void* /*edx*/) {
    return rd<uint32_t>(self, 0x20);
}

} // namespace h2::impl
