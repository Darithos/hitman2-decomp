// FUN_0042c120 -- 0x0042C120 -- null-guarded initializer: if the object (ECX) is not null, call 0x00472250 on it with the EDX value as its argument; otherwise return 0.
//
//   uint32_t __fastcall FUN_0042c120(void* self /*ECX*/, uint32_t arg /*EDX*/);   // TRUE REGISTER convention: ECX and EDX are both inputs, no stack argument, plain RET
//
//   if (ecx == 0) return 0;                       // `xor eax,eax`: all of EAX
//   return 0x00472250(ecx, arg = edx);            // __thiscall, one stack argument (`push edx ; call`), RET 4 (0x00472250: `mov eax,ecx ; mov ecx,[esp+4] ; mov [eax],0 ; mov [eax+4],ecx ; ret 4`)
//
// Decided from the asm and the three callers (0x0042AAEC, 0x0042AB51, 0x0042ABBB: `mov edx,[esi+0xC] ; mov ecx,eax ; (mov [esi],eax) ; call`, nothing pushed, no `add esp` after).
// EAX AT THE RET: the call's result (the callee writes all of EAX: `mov eax,ecx`), or 0.
// Verified in the function lab (tests/lab/FUN_0042c120.cpp), the callee mocked (it pops 4). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0042c120(void* self, uint32_t arg) {
    if (self == nullptr) return 0u;
    return h2::callThis<uint32_t>(0x00472250, self, arg);
}

} // namespace h2::impl
