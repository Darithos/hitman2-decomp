// ZIKLNKOBJ vtable slot 246 -- 0x004709D0 -- call 0x004722C0 on the object at this+0x1F5 and report success.
//
//   uint32_t __thiscall ZIKLNKOBJ_vf246(ZIKLNKOBJ* this, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4);    // RET 0x10 (all four arguments unused); EAX see below
//
// r = 0x004722C0(ECX = *(this + 0x1F5))        (__thiscall, no stack args, plain RET; result's upper bits are kept, see below)
// return (r & 0xFFFFFF00) | 1;
//
// EAX AT THE RET: `mov al,1` follows the call, so only AL is written: bits 8..31 are what 0x004722C0 left in EAX. 0x004722C0 begins with `mov eax,fs:[0]` (a full write of EAX
// before any branch), so its result never depends on the caller's EAX and the plain call result is exactly the original's EAX (no entryEax / thunk needed).
// Verified in the function lab (tests/lab/ZIKLNKOBJ_vf246.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZIKLNKOBJ_vf246(void* self, void* /*edx*/, uint32_t /*a1*/, uint32_t /*a2*/, uint32_t /*a3*/, uint32_t /*a4*/) {
    const uint32_t r = h2::callThis<uint32_t>(0x004722C0, rdp(self, 0x1F5));
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
