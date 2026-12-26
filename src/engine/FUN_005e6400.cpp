// FUN_005e6400 -- 0x005E6400 -- allocate a 0x1D-byte SDL map node and construct the string at +0xD from `a`; returns the node.
//
//   uint32_t __thiscall FUN_005e6400(void* this, uint32_t a);      // RET 4; ECX is not read (callers 0x005E5DC7 / 0x005E5DE0 / 0x005E62E8 / 0x005E6376 push one argument); EAX = the new block
//
//   p = 0x005C9380(0x1D) ;                // __stdcall (RET 4), allocator; ECX is overwritten at its first instructions (not read); EAX = the block (set by `mov eax,[0x6643CC]` first)
//   0x005E6440(ECX = p + 0xD, EDX = a) ;  // REGISTER convention: ECX = the string object, EDX = the source (read at its entry), no stack argument, plain RET; result dead
//   return p ;                            // `mov eax,esi`: all of EAX
//
// Verified in the function lab (tests/lab/FUN_005e6400.cpp: both callees mocked, 0x005E6440 as a __fastcall(ecx, edx) mock that logs both). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005e6400(void* /*ecx*/, void* /*edx*/, uint32_t a) {
    const uint32_t p = h2::callStd<uint32_t>(0x005C9380, 0x1Du);
    reinterpret_cast<uint32_t(__fastcall*)(uint32_t, uint32_t)>(h2::resolveCall(0x005E6440))(p + 0xDu, a);
    return p;
}

} // namespace h2::impl
