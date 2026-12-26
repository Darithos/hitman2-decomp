// FUN_005eac50 -- 0x005EAC50 -- SDL engine: case-insensitive compare of the bytes at two pointers: `dl = [edx] ; cl = [ecx] ; tail jmp 0x005B2340`.
//
//   uint32_t __fastcall FUN_005eac50(const char* a /*ECX*/, const char* b /*EDX*/);     // TRUE REGISTER convention: ECX and EDX are both inputs; plain RET, no stack argument
//                                                                                        // (caller 0x005EAA56 in FUN_005EA9F0: `mov edx,ebx ; lea ecx,[esp+0x25] ; call ; test al,al`)
//
//   DL = [EDX] ; CL = [ECX]            // only the LOW BYTES are replaced: bits 8..31 of ECX / EDX stay the pointers' upper bytes
//   return 0x005B2340(ECX, EDX)        // tail jump: __fastcall-like plain RET function, reads only CL / DL (folds 'A'..'Z' to lower case), `xor eax,eax ; cmp cl,dl ; setz al ; ret`
//
// EAX at the RET = the callee's, which writes ALL of EAX on its only path (0 or 1): no entryEax. The two registers are passed with the upper bytes the original leaves (the lab mock logs the
// full ECX / EDX). The tail jump is a call here (nothing follows it; the callee takes no stack argument): R4.
// Verified in the function lab (tests/lab/FUN_005eac50.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005eac50(uint32_t a, uint32_t b) {
    const uint32_t dl = h2::rd<uint8_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(b)), 0);
    const uint32_t cl = h2::rd<uint8_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(a)), 0);
    const uint32_t edx = (b & 0xFFFFFF00u) | dl;
    const uint32_t ecx = (a & 0xFFFFFF00u) | cl;
    typedef uint32_t(__fastcall * Fn)(uint32_t, uint32_t);
    return reinterpret_cast<Fn>(h2::resolveCall(0x005B2340))(ecx, edx);
}

} // namespace h2::impl
