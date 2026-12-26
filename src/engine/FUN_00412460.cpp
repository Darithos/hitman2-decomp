// FUN_00412460 -- 0x00412460 -- sysinputhaptics.cpp: opens a haptics resource through the stream-like object a1 and sets it up; returns AL = 1 when every step succeeds.
//   Every call below goes through a vtable slot of an object that is passed as the FIRST STACK ARGUMENT (the slot is loaded with `mov ecx,[obj] ; call [ecx+slot]`: ECX holds the vtable pointer but the callees are __stdcall methods that do not read it).
//   r = a1->vf3 (+0x0C, stdcall: a1, this+0x1A6, &[this+0x12], 0);   if (r) return r & ~0xFF                                    // the first call stores the stream object into [this+0x12]
//   s = [this+0x12];   r = s->vf11 (+0x2C: s, 0x0065F9FC);              if (r) return r & ~0xFF
//   r = s->vf13 (+0x34: s, [g_pSysInterface + 0x7D8], 6);               if (r) return r & ~0xFF
//   { 0x14, 0x10, 0, 0, 0x14 } = the 20-byte parameter block on the frame;   r = s->vf6 (+0x18: s, 1, &block);   if (r) return r & ~0xFF
//   if ([this+0x12]) r = this->vf3() (+0x0C, thiscall, no args);   return (r & ~0xFF) | 1
//
//   uint32_t __thiscall FUN_00412460(void* this, void* a1);   // RET 4
//   EAX AT THE RET: the failing step's result with AL cleared (`xor al,al`), or the last EAX (the vf18 result 0, or the final slot-3 result) with AL = 1: all 32 bits kept (tracked in `r` below).
//   Global: g_pSysInterface 0x006A8C64 (pointer, field +0x7D8). receiver unknown slots (a1: 3; the stream: 11 / 13 / 6; this: 3).
// Verified in the function lab (tests/lab/FUN_00412460.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00412460(void* self, void* /*edx*/, void* a1) {
    uint8_t* const t = static_cast<uint8_t*>(self);
    uint32_t r = h2::callStd<uint32_t>(h2::rd<uint32_t>(h2::rdp(a1, 0), 0x0C), a1, t + 0x1A6, t + 0x12, 0u);
    if (r != 0) return r & ~0xFFu;
    void* s = h2::rdp(t, 0x12);
    r = h2::callStd<uint32_t>(h2::rd<uint32_t>(h2::rdp(s, 0), 0x2C), s, 0x0065F9FCu);
    if (r != 0) return r & ~0xFFu;
    const uint32_t v = h2::rd<uint32_t>(h2::gp(0x006A8C64), 0x7D8);
    s = h2::rdp(t, 0x12);
    r = h2::callStd<uint32_t>(h2::rd<uint32_t>(h2::rdp(s, 0), 0x34), s, v, 6u);
    if (r != 0) return r & ~0xFFu;
    uint32_t block[5] = {0x14u, 0x10u, 0u, 0u, 0x14u};
    s = h2::rdp(t, 0x12);
    r = h2::callStd<uint32_t>(h2::rd<uint32_t>(h2::rdp(s, 0), 0x18), s, 1u, block);
    if (r != 0) return r & ~0xFFu;
    if (h2::rd<uint32_t>(t, 0x12) != 0) r = h2::vcall<uint32_t>(self, 3);
    return (r & ~0xFFu) | 1u;
}

} // namespace h2::impl
