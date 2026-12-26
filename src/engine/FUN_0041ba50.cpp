// FUN_0041ba50 -- 0x0041BA50 -- vtable slot 34 (0x0063C1E0) of the locked heap-wrapper class (vtable 0x0063C158): free every block of the list headed at [this+0x18].
//
//   uint32_t __thiscall FUN_0041ba50(void* this);                      // plain RET; EAX = 0 (the loop only ends when `mov eax,[esi+0x18]` loaded 0)
//
//   while ((n = [this+0x18]) != 0) this->vf003(n + 0x20);              // vtable +0xC, __thiscall, 1 stack arg: slot 3 = 0x0041B8B0 (RET 4); the head is RE-READ after every call
//   return 0;
// The vtable is read just before each call (`mov edx,[esi]`). The result of the slot-3 call is overwritten by the next `mov eax,[esi+0x18]`, so it never reaches the caller.
// Verified in the function lab (tests/lab/FUN_0041ba50.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall FUN_0041ba50(void* self, void* /*edx*/) {
    uint32_t n;
    while ((n = rd<uint32_t>(self, 0x18)) != 0) {
        h2::vcall<uint32_t>(self, 3, n + 0x20u);
    }
    return 0u;
}

} // namespace h2::impl
