// FUN_0041b8b0 -- 0x0041B8B0 -- vtable slot 3 (0x0063C164) of the locked heap-wrapper class (vtable 0x0063C158): the thread-safe wrapper of FUN_0041a9d0 (free).
//
//   bool __thiscall FUN_0041b8b0(void* this, uint32_t p);              // RET 4; AL = the AL of 0x0041A9D0, bits 8..31 = the EAX the unlock call (slot 56) leaves
//
//   this->vf057();                      // vtable +0xE4, no arguments: slot 57 = 0x0041BA90 (EnterCriticalSection(0x006A8314))
//   bl = 0x0041A9D0(this, p) & 0xFF;    // __thiscall, RET 4; only AL is kept (in BL)
//   r = this->vf056();                  // vtable +0xE0, no arguments: slot 56 = 0x0041BA80 (LeaveCriticalSection); its EAX stays in EAX
//   return (r & 0xFFFFFF00) | bl;       // `mov al,bl` writes only AL
//
// EAX: the original returns with `mov al,bl` and nothing else after the unlock call, so bits 8..31 are the unlock call's EAX (here the API result its thunk leaves in EAX; the thunk
// 0x0041BA80 writes all of EAX through the call, it is not a partial-EAX callee). Declared uint32_t so those bits are returned.
// Verified in the function lab (tests/lab/FUN_0041b8b0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall FUN_0041b8b0(void* self, void* /*edx*/, uint32_t p) {
    h2::vcall<uint32_t>(self, 57);
    const uint32_t bl = h2::callThis<uint32_t>(0x0041A9D0, self, p) & 0xFFu;
    const uint32_t r = h2::vcall<uint32_t>(self, 56);
    return (r & 0xFFFFFF00u) | bl;
}

} // namespace h2::impl
