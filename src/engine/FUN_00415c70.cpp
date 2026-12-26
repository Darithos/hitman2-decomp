// FUN_00415c70 -- 0x00415C70 -- `return 0x00415C30(0x00415C00(this))`: look up the module handle for the address in ECX (0x00415C00), then tail-jump to 0x00415C30 with it in ECX.
//
//   uint32_t __thiscall FUN_00415c70(void* this);   // plain RET, no stack arguments; EAX = the result of 0x00415C30 (a tail call)
//
//   call 0x00415C00      ; __thiscall, ECX = this (the address to query), no stack args; returns EAX = a handle or 0 (it writes the whole of EAX on its only path)
//   mov  ecx,eax
//   jmp  0x00415C30      ; tail call, __thiscall, no stack args; every path writes the whole of EAX (0x683B2C, the buffer 0x6A5D08 or buffer+file-name offset)
//
// Convention: __thiscall (ECX flows into 0x415C00, which reads it); callers 0x00415E84 and 0x00416004 pass ECX from a loaded value and push nothing.
// EAX AT THE RET: that of the tail callee. Both callees write EAX fully on every path (tools/audit_callee_eax.py: not leaky), so a plain call is exact.
// 0x00415C00 and 0x00415C30 import kernel32 functions (VirtualQuery, GetModuleFileNameA): they are UNTESTABLE in the lab by themselves; here both are mocked.
// Verified in the function lab (tests/lab/FUN_00415c70.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00415c70(void* self, void* /*edx*/) {
    const uint32_t h = h2::callThis<uint32_t>(0x00415C00, self);
    return h2::callThis<uint32_t>(0x00415C30, reinterpret_cast<void*>(static_cast<uintptr_t>(h)));
}

} // namespace h2::impl
