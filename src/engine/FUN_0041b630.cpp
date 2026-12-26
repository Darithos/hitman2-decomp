// FUN_0041b630 -- 0x0041B630 -- vtable slot 1 (0x0063C15C) of the locked heap-wrapper class (vtable 0x0063C158): the thread-safe wrapper of FUN_0041a940 (allocate).
//
//   uint32_t __thiscall FUN_0041b630(void* this, uint32_t size);       // RET 4; EAX = the result of 0x0041A940 (kept in EDI across the unlock)
//
//   this->vf057();                      // vtable +0xE4, no arguments: slot 57 = 0x0041BA90 (EnterCriticalSection(0x006A8314)); `push edi` before it is only a register save
//   r = 0x0041A940(this, size);         // __thiscall, RET 4
//   this->vf056();                      // vtable +0xE0, no arguments: slot 56 = 0x0041BA80 (LeaveCriticalSection)
//   return r;
// (The vtable is re-read for the second call: `mov edx,[esi]`.) 0x0041A940 writes all of EAX on every path (see FUN_0041a940.cpp).
// Verified in the function lab (tests/lab/FUN_0041b630.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall FUN_0041b630(void* self, void* /*edx*/, uint32_t size) {
    h2::vcall<uint32_t>(self, 57);
    const uint32_t r = h2::callThis<uint32_t>(0x0041A940, self, size);
    h2::vcall<uint32_t>(self, 56);
    return r;
}

} // namespace h2::impl
