// ZAnimDefsList_UpdateEnd -- 0x004578C0 -- once the system time (g_pSysInterface+0x38) has moved on from the stamp at this+0xC, invalidate the cached frame (this+4 = -1) and set the end
// time at this+0x10 to now + 0x1000. Direct callers: GetActiveAnim (0x0045870F, 0x0052ACA4: `lea ecx,[esi+0xDC] ; call`).
//
//   uint32_t __thiscall ZAnimDefsList_UpdateEnd(void* this);    // plain RET, no stack argument; EAX = [this+0xC] when it equals the system time, else this+0x10 (the `lea eax,[ecx+0x10]`)
//
//   sys = g_pSysInterface ;  if ([this+0xC] == [sys+0x38]) return [this+0xC] ;          // `mov eax,[ecx+0xC] ; cmp eax,[edx+0x38] ; jz ret` : EAX = the field
//   [this+4] = -1 ;
//   [this+0x10] = [ [g_pSysInterface] + 0x38 ] + 0x1000 ;       // the global and the field are RE-READ (`mov edx,[0x6A8C64]` again), the sum is built in a TIMETYPE temporary
//   return this + 0x10 ;
//
// The original copies the sum through a TIMETYPE temporary on the stack (the PS2 twin: TIMETYPE::TIMETYPE x2) and skips the store when `this+0x10 == &temporary` (`cmp eax,ecx ; jz`):
// that can never be true (the temporary is the callee's own `push ecx` slot, below every caller frame), so the check is not reproduced; the instructions are still executed
// (only the branch is not taken).
// Global read: g_pSysInterface 0x006A8C64 (a pointer, twice). Verified in the function lab (tests/lab/ZAnimDefsList_UpdateEnd.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZAnimDefsList_UpdateEnd(void* self, void* /*edx*/) {
    const uint32_t stamp = h2::rd<uint32_t>(self, 0xC);
    if (stamp == h2::rd<uint32_t>(h2::gp(0x006A8C64), 0x38)) return stamp;
    h2::wr<uint32_t>(self, 4, 0xFFFFFFFFu);
    const uint32_t end = h2::rd<uint32_t>(h2::gp(0x006A8C64), 0x38) + 0x1000u;
    h2::wr<uint32_t>(self, 0x10, end);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)) + 0x10u;
}

} // namespace h2::impl
