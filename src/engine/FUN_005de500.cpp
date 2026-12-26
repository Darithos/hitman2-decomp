// FUN_005de500 -- 0x005DE500 -- allocate one 0x1D-byte node and construct a copy of `src` in its embedded member at node+0xD; returns the node.
//
//   uint32_t __stdcall-shaped FUN_005de500(<ECX ignored>, uint32_t src);       // RET 4; never reads ECX (the caller's `mov ecx,esi` is dead)
//
//   node = 0x005C9380(0x1D);                       // allocator, __stdcall, one stack argument (RET 4); writes all of EAX
//   0x005DE540(ECX = node + 0xD, EDX = src);       // TRUE REGISTER CONVENTION (ECX and EDX are inputs, plain RET, no stack argument); SEH function, result dead
//   return node;                                   // `mov eax,esi`: all of EAX
//
// Callers (direct): 0x005DD4B7, 0x005DD4D0 (FUN_005dd450), 0x005DE3E8, 0x005DE476 (FUN_005de380): `push src ; mov ecx,esi ; call`.
// Verified in the function lab (tests/lab/FUN_005de500.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005de500(void* /*ecx*/, void* /*edx*/, uint32_t src) {
    const uint32_t node = h2::callStd<uint32_t>(0x005C9380, 0x1Du);
    reinterpret_cast<uint32_t(__fastcall*)(uint32_t, uint32_t)>(h2::resolveCall(0x005DE540))(node + 0xDu, src);
    return node;
}

} // namespace h2::impl
