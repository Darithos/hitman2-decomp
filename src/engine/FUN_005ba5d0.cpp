// FUN_005ba5d0 -- 0x005BA5D0 -- iozip.cpp: constructor-style reset of a 0x70-byte record: zero it, register it with the geometry manager, initialise its transform, mark it.
//
//   uint32_t __thiscall FUN_005ba5d0(void* this);        // plain RET, no stack argument; EAX = this (`mov eax,esi`), all of it
//
//   memset(this, 0, 0x70) ;                              // `xor eax,eax ; mov ecx,0x1c ; mov edi,esi ; rep stosd`
//   m = [[[0x006643D8]] + 0x98] + 4 ;                    // 0x006643D8 is an .rdata cell holding 0x006A8C64 (&g_pSysInterface): m = [[g_pSysInterface + 0x98] + 4] = the geometry manager (vtable 0x0063F598)
//   m.vf13(this) ;                                       // `mov eax,[ecx] ; push esi ; call [eax+0x34]`: slot 13 of the manager class = 0x00428220 (RET 4, ONE argument), result dead
//   0x005C2BE0(this) ;                                   // __thiscall, plain RET (writes an identity transform into this+0x00..0x20), result dead
//   [this+0x6C] = 0 ; byte [this+0x58] = 0 ; [this+0x54] = 0 ;
//   [this+0x3C] = [this+0x3C] | 0x01000000 ;             // the dword is read AFTER the two calls
//   return this ;
// EAX at the ret = this in full on the only path; the call results are dead (overwritten by `mov eax,esi`).
// Globals: 0x006643D8 is .rdata (constant); g_pSysInterface 0x006A8C64 is read once (pointer fixture). Limit: the receiver of the vcall is a loaded pointer; slot 13 is taken from the manager class stored at
// vtable 0x0063F598 (as the verified sibling FUN_005bb070 does for slot 19); EDX at the call (= [sys+0x98]) is not reproduced because the result and the target's EDX use are dead/unread there.
// Verified in the function lab (tests/lab/FUN_005ba5d0.cpp). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005ba5d0(void* self, void* /*edx*/) {
    std::memset(self, 0, 0x70);
    const void* const sys = h2::gp(h2::g<uint32_t>(0x006643D8));
    const void* const edb = h2::rdp(sys, 0x98);
    const void* const m = h2::rdp(edb, 4);
    h2::vcall<uint32_t>(m, 13, self);                                   // slot 13 of the manager (vtable 0x0063F598 = 0x00428220), RET 4
    h2::callThis<uint32_t>(0x005C2BE0, self);
    uint32_t flags = h2::rd<uint32_t>(self, 0x3C);
    h2::wr<uint32_t>(self, 0x6C, 0u);
    h2::wr<uint8_t>(self, 0x58, 0);
    flags |= 0x01000000u;
    h2::wr<uint32_t>(self, 0x54, 0u);
    h2::wr<uint32_t>(self, 0x3C, flags);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
