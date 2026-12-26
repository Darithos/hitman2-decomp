// FUN_005c2080 -- 0x005C2080 -- copy 9 dwords (36 bytes, a 3x3 float matrix) from EDX to ECX: a TRUE REGISTER convention, `rep movsd` with ESI = src, EDI = dst.
//
//   void __fastcall FUN_005c2080(void* dst /*ECX*/, const void* src /*EDX*/);      // plain RET, no stack argument; 106 callers (ZeroOut, FUN_004349F0, GetRootTM, SetRootTM ...): `mov edx,src ; mov ecx,dst ; call`
//
//   for (i = 0; i < 9; ++i) dst[i] = src[i] ;              // forward, one dword at a time (an overlapping source/destination behaves like the string instruction, DF clear); ESI/EDI saved by the original
//
// EAX: never written (the caller's EAX comes back); ECX and EDX are both inputs, so `entryEax` is impossible: `void`. The call-site scan found no caller that reads EAX before writing it
// (8 sites return right after the call: the enclosing function's own EAX contract; one site reads AL after loading AL itself).
// Verified in the function lab (tests/lab/FUN_005c2080.cpp). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

void __fastcall FUN_005c2080(void* dst, const void* src) {
    volatile uint32_t* d = static_cast<volatile uint32_t*>(dst);
    const volatile uint32_t* s = static_cast<const volatile uint32_t*>(src);
    for (int i = 0; i < 9; ++i) {
        const uint32_t v = s[i];
        d[i] = v;
    }
}

} // namespace h2::impl
