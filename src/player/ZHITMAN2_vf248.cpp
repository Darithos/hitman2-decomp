// ZHITMAN2 vtable slot 248 -- 0x00521650 -- guarded tail call: return 0 unless the system interface has a handler object, this has a link and no blocking flag; else 0x00471C90(this, a1).
//
//   uint32_t __thiscall ZHITMAN2_vf248(ZHITMAN2* this, uint32_t a1);      // RET 4; EAX = 0 or the result of 0x00471C90 (a TAIL JUMP: its RET 4 is ours)
//
//   if (g_pSysInterface->0x189C == 0) return 0;                  // `mov eax,[0x6A8C64] ; mov edx,[eax+0x189C] ; test edx,edx`
//   if (this->0x128 == 0) return 0;
//   f = this->0x440;  if ((f & 0x400) && !(f & 2)) return 0;     // test ah,4 ; jz skip ; test al,2 ; jz -> 0
//   if (this->0xB61 & 0x20) return 0;                            // byte test
//   return 0x00471C90(this, a1);                                 // `mov edx,[esp+4] ; mov [esp+4],edx ; jmp 0x00471C90`: the argument slot is rewritten with itself (no effect), ECX = this
//
// EAX at every exit: `xor eax,eax` (0, full) or the result of the tail callee. The callee 0x00471C90 (RET 4, thiscall) starts with `mov eax,[0x6A8C64]` and ends in the result of a
// call or `xor eax,eax` (tools/audit_callee_eax.py: not leaky), so the EAX it is entered with (the flag word [this+0x440], loaded just before) cannot reach the caller; a plain call is exact.
// Global read: 0x006A8C64 (pointer, read once; only the dword at +0x189C is tested, nothing is dereferenced).
// Verified in the function lab (tests/lab/ZHITMAN2_vf248.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZHITMAN2_vf248(void* self, void* /*edx*/, uint32_t a1) {
    void* const sys = h2::gp(0x006A8C64);
    if (h2::rd<uint32_t>(sys, 0x189C) == 0u) return 0u;
    if (h2::rd<uint32_t>(self, 0x128) == 0u) return 0u;
    const uint32_t f = h2::rd<uint32_t>(self, 0x440);
    if ((f & 0x400u) != 0u && (f & 0x2u) == 0u) return 0u;
    if ((h2::rd<uint8_t>(self, 0xB61) & 0x20u) != 0u) return 0u;
    return h2::callThis<uint32_t>(0x00471C90, self, a1);
}

} // namespace h2::impl
