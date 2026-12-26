// FUN_005c17f0 -- 0x005C17F0 -- hash a key into a table slot (a multiplicative / Fibonacci hash): h = low 32 bits of key * 0x9E3779B9, result = the HIGH dword of the 64-bit product h * capacity (this->8). 64-bit multiplies through __allmul.
//
//   uint32_t __thiscall FUN_005c17f0(void* this, uint32_t key);        // RET 4; EAX = the high dword (EDX) of the second 64-bit product (full EAX, see below)
//
//   t = 0x005A2380(key, 0, 0x9E3779B9, 0xFFFFFFFF);                    // __allmul-style helper: __stdcall, FOUR dword arguments (RET 0x10), returns EDX:EAX = the low 64 bits of (a_hi:a_lo) * (b_hi:b_lo)
//   r = 0x005A2380((uint32_t)t /*EAX only; EDX is dropped*/, 0, this->8 /*capacity, re-read after the call*/, 0);
//   return (uint32_t)(r >> 32);                                        // `mov eax,edx` after the call: EAX = the callee's EDX
//
// Pushes (C argument order): first call `push -1 ; push 0x9E3779B9 ; push 0 ; push eax(key)` = (key, 0, 0x9E3779B9, -1); second call `push edx(0) ; push ecx([esi+8]) ; push edx(0) ; push eax(t.lo)` =
// (t.lo, 0, capacity, 0). Callee 0x005A2380: `RET 0x10`, no ECX (reads only [esp+4..+0x10]); it returns the 64-bit product in EDX:EAX.
// Convention from the asm (ECX = this saved in ESI, `RET 4`) and the callers (LoadMsgs 0x00420D52, RegisterZMsg 0x0042087C, FUN_00424F30: `push key ; mov ecx,<map> ; call`): __thiscall, one stack argument.
// Verified in the function lab (tests/lab/FUN_005c17f0.cpp): the callee is mocked and returns a random 64-bit value; the full EAX (= the callee's EDX) is compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005c17f0(void* self, void* /*edx*/, uint32_t key) {
    const uint64_t t = h2::callStd<uint64_t>(0x005A2380, key, 0u, 0x9E3779B9u, 0xFFFFFFFFu);
    const uint32_t capacity = h2::rd<uint32_t>(self, 8);
    const uint64_t r = h2::callStd<uint64_t>(0x005A2380, static_cast<uint32_t>(t), 0u, capacity, 0u);
    return static_cast<uint32_t>(r >> 32);
}

} // namespace h2::impl
