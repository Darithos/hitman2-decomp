// FUN_0060ec90 -- 0x0060EC90 -- ZCollisionBox: copy a 36-byte block into this+0xC and two 3-float vectors into this+0x30 / this+0x3C.
//
//   uint32_t __thiscall FUN_0060ec90(void* this, const void* a1, const float* a2, const float* a3);    // RET 0xC; EAX = the dword loaded from a3+8
//
//   0x005C2080(ECX = this+0xC, EDX = a1)         // register convention (ECX, EDX), no stack argument, plain RET; `rep movsd` of 9 dwords [EDX] -> [ECX]; never writes EAX
//   this+0x30 = a2[0]; this+0x34 = a2[1]; this+0x38 = a2[2];       // raw dword copies, load / store interleaved as in the original
//   this+0x3C = a3[0]; this+0x40 = a3[1]; this+0x44 = a3[2];
//   return a3[2] (raw dword);                                      // the last `mov eax,[eax+8]` stays in EAX
//
// EAX AT THE RET: the load of a3+8 (a full `mov eax,[eax+8]`); 0x005C2080 does not touch EAX and the following `mov eax,[esp+0xc]` overwrites it anyway.
// Callers read it? Unknown (6 call sites); returned in full to be safe.
// Callee arity: 0x005C2080 has no stack argument (plain RET), checked in its asm; ECX and EDX are both inputs.
// Verified in the function lab (tests/lab/FUN_0060ec90.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;

uint32_t __fastcall FUN_0060ec90(void* self, void* /*edx*/, const void* a1, const void* a2, const void* a3) {
    // 0x005C2080: ECX = destination, EDX = source (`rep movsd`, ECX = 9)
    reinterpret_cast<void(__fastcall*)(void*, const void*)>(h2::resolveCall(0x005C2080))(static_cast<uint8_t*>(self) + 0xC, a1);
    wr<uint32_t>(self, 0x30, rd<uint32_t>(a2, 0));
    wr<uint32_t>(self, 0x34, rd<uint32_t>(a2, 4));
    wr<uint32_t>(self, 0x38, rd<uint32_t>(a2, 8));
    wr<uint32_t>(self, 0x3C, rd<uint32_t>(a3, 0));
    wr<uint32_t>(self, 0x40, rd<uint32_t>(a3, 4));
    const uint32_t last = rd<uint32_t>(a3, 8);
    wr<uint32_t>(self, 0x44, last);
    return last;
}

} // namespace h2::impl
