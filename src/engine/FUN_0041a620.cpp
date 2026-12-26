// FUN_0041a620 -- 0x0041A620 -- call 0x0041A170 and then tail-call 0x0041A0E0, both on the object in g_pSysInterface (0x006A8C64).
//
//   uint32_t __thiscall FUN_0041a620(void* /*this: ignored*/);   // plain RET, no stack arguments; EAX = the result of 0x0041A0E0
//
//   0x0041A170(ecx = g[0x006A8C64])      __thiscall, no stack args (SEH frame, 118 bytes); result not used
//   return 0x0041A0E0(ecx = g[0x006A8C64])   tail `jmp`: __thiscall, no stack args, plain RET (SEH frame, 142 bytes)
//
// The global is RE-READ for the second call (`mov ecx,[g]` appears twice). Convention: ECX is overwritten before any use; the only caller 0x004174FC loads ECX = this and pushes
// nothing, so the function is a __thiscall method that ignores `this` (written as __fastcall(void*, void*)).
// EAX AT THE RET: that of the tail callee, which writes EAX on every path (`mov eax,[esi+0x21B1]` ... `call free` ... `mov ecx,..`: tools/audit_callee_eax.py: not leaky).
// Verified in the function lab (tests/lab/FUN_0041a620.cpp), both callees mocked. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0041a620(void* /*ecx*/, void* /*edx*/) {
    h2::callThis<uint32_t>(0x0041A170, h2::gp(0x006A8C64));
    return h2::callThis<uint32_t>(0x0041A0E0, h2::gp(0x006A8C64));
}

} // namespace h2::impl
