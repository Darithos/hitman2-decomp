// FUN_004db8e0 -- 0x004DB8E0 -- particle pair helper (particle3.cpp): look up two 0x34-byte particle records i and j in the table a2 and call 0x004DB7D0 on their +0xC vectors.
//
//   uint32_t __fastcall FUN_004db8e0(uint32_t i /*ECX*/, uint32_t j /*EDX*/, uint32_t a1, uint8_t* a2);      // RET 8: ECX and EDX are INPUTS, two stack arguments
//
//   pi = a2 + i * 0x34 ;  pj = a2 + j * 0x34                                        // `imul ecx,ecx,0x34 ; imul edx,edx,0x34 ; add ecx,a2 ; add edx,a2`
//   return 0x004DB7D0(ECX = pi + 0xC, EDX = pj + 0xC, [pi+0x30], [pj+0x30], a1);       // register convention (ECX, EDX) + 3 stack arguments, RET 0xC (read in its asm);
//                                                                                    // the stack arguments are pushed a1 first, then [pj+0x30], then [pi+0x30]
//
// EAX AT THE RET: the result of 0x004DB7D0 untouched. Callee-EAX: 0x004DB7D0 writes all of EAX on its only path (`mov eax,[esp+0x28]` before its x87 block, RET 0xC at the end),
// so a plain call returns the right value. The loads are in the original's order ([pj+0x30] before [pi+0x30]); 32-bit wrap-around arithmetic as the imul/add.
// Callers: ZeroOut (4 sites): `ecx = i, edx = j` loaded by the caller (register convention confirmed by the callee's asm: it spills ECX and EDX first).
// Verified in the function lab (tests/lab/FUN_004db8e0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_004db8e0(uint32_t i, uint32_t j, uint32_t a1, uint32_t a2) {
    const uint32_t pi = a2 + i * 0x34u;
    const uint32_t pj = a2 + j * 0x34u;
    const uint32_t vj = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(pj)), 0x30);
    const uint32_t vi = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(pi)), 0x30);
    // 0x004DB7D0: __fastcall-shaped (ECX = pi + 0xC, EDX = pj + 0xC), stack arguments ([pi+0x30], [pj+0x30], a1), the callee pops 0xC.
    return reinterpret_cast<uint32_t(__fastcall*)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t)>(h2::resolveCall(0x004DB7D0))(pi + 0xCu, pj + 0xCu, vi, vj, a1);
}

} // namespace h2::impl
