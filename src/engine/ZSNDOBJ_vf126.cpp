// ZSNDOBJ vtable slot 126 -- 0x00454FE0 -- forwards its FIRST stack argument as the `this` (ECX) of 0x005B30B0, ignoring `this` and the second argument.
//
//   uint32_t __thiscall ZSNDOBJ_vf126(ZSNDOBJ* this /*unused*/, uint32_t a1, uint32_t a2 /*unused*/);   // RET 8; EAX = the result of 0x005B30B0
//
//   mov ecx,[esp+4] ; call 0x005B30B0 ; ret 8
//
// 0x005B30B0 (thiscall, no stack argument, plain RET): ECX is a byte COUNT here (not a pointer): it fills the global scratch buffer 0x006B6A30 with that many spaces, writes a NUL
// after them and returns the buffer address 0x006B6A30. ECX = a1 is therefore a size, which is why the original takes it from the stack and not from `this`.
// EAX AT THE RET: the callee's result, unchanged (the call is the last instruction before the `ret`). Callee-EAX check: 0x005B30B0 writes EAX on both of its paths
// (`xor eax,eax` at entry, then `mov eax,0x6B6A30` before each ret; tools/audit_callee_eax.py: not leaky), so a plain call returns exactly what the original returns.
// Unchecked by the lab: the real callee (mocked: it writes the global buffer 0x006B6A30, a .data/.bss address that is not declared as a fixture).
// Verified in the function lab (tests/lab/ZSNDOBJ_vf126.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZSNDOBJ_vf126(void* /*self*/, void* /*edx*/, uint32_t a1, uint32_t /*a2*/) {
    return h2::callThis<uint32_t>(0x005B30B0, reinterpret_cast<const void*>(static_cast<uintptr_t>(a1)));
}

} // namespace h2::impl
