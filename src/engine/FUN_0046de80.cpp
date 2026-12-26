// FUN_0046de80 -- 0x0046DE80 -- test an element of the 16-byte array at [this+0x5A]: 1 when its +0xC field is null or its +4 field (a tick/time value) is signed-less than
// g_pSysInterface+0x38 minus 0x5000, else 0.
//
//   uint32_t __thiscall FUN_0046de80(void* this, uint32_t index);     // RET 4; EAX = 0 (`xor eax,eax`) or 1 (`mov eax,1`), written in full
//
//   e = [this+0x5A] + (index << 4)
//   if ([e+0xC] == 0) return 1
//   sys = [0x006A8C64]                                   // g_pSysInterface (only read when [e+0xC] != 0)
//   return (int32)[e+4] < (int32)([sys+0x38] - 0x5000)   // `sub ecx,0x5000 ; cmp edx,ecx ; jl`  -> 1, else 0
//
// Convention from the asm (ECX read before written, one stack argument, RET 4) and the two callers (0x0046DF27, 0x0046E2B7: `push idx ; mov ecx,this ; call ; test al,al`).
// Global read: 0x006A8C64 (a pointer, dereferenced). Verified in the function lab (tests/lab/FUN_0046de80.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

namespace {
inline void* at(uint32_t a) { return reinterpret_cast<void*>(static_cast<uintptr_t>(a)); }
}

uint32_t __fastcall FUN_0046de80(void* self, void* /*edx*/, uint32_t index) {
    const uint32_t e = h2::rd<uint32_t>(self, 0x5A) + (index << 4);
    if (h2::rd<uint32_t>(at(e), 0xC) == 0u) return 1u;
    const uint32_t limit = h2::rd<uint32_t>(h2::gp(0x006A8C64), 0x38) - 0x5000u;
    const uint32_t stamp = h2::rd<uint32_t>(at(e), 4);
    return (static_cast<int32_t>(stamp) < static_cast<int32_t>(limit)) ? 1u : 0u;
}

} // namespace h2::impl
