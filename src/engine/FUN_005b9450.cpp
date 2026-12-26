// FUN_005b9450 -- 0x005B9450 -- (iozip.cpp by its neighbours; no Ghidra function: reached only by the tail jmp at 0x0041A7F7 of the verified thunk FUN_0041a7f0) sum the second dword of
// each of the [this+8] 8-byte records at [this] and test the sum against [this+0xC].
//
//   uint32_t __thiscall FUN_005b9450(void* this);     // plain RET, no stack argument
//
//   n = [this+8]; sum = 0;
//   if (n) { p = [this] + 4; do { sum += [p]; p += 8; } while (--n); }   // EAX = p (the record pointer) after the loop
//   AL = (sum == [this+0xC]);                                            // `sete al`: only AL is written
//
// EAX (R1): only AL is defined by the compare; bits 8..31 are the loop's record pointer when n != 0, and the CALLER's EAX when n == 0 (the loop is skipped and nothing writes EAX), so the
// second parameter is `entryEax` (the hook stub copies the caller's EAX into EDX). EDX ends as the sum in the original (not a result register; not reproduced on purpose).
// Padding: `nop` at 0x005B945F (1 byte, executed once on the loop entry) is not reproduced: pad 005B945F(1 byte, skipped).
// Verified in the function lab (tests/lab/FUN_005b9450.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005b9450(void* self, uint32_t entryEax) {
    uint32_t n = h2::rd<uint32_t>(self, 8);
    uint32_t sum = 0;
    uint32_t eax = entryEax;
    if (n != 0u) {
        eax = h2::rd<uint32_t>(self, 0) + 4u;
        do {
            sum += h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(eax)), 0);
            eax += 8u;
        } while (--n != 0u);
    }
    const uint32_t al = (sum == h2::rd<uint32_t>(self, 0xC)) ? 1u : 0u;
    return (eax & 0xFFFFFF00u) | al;
}

} // namespace h2::impl
