// FUN_00429fd0 -- 0x00429FD0 -- close a gap in a dword array: shift the following dwords down by one slot until the next dword has bit 0 set (caller FUN_00429DA0 0x00429E39:
// `push ecx ; mov ecx,edi ; call`: ECX is NOT an input here, the callee loads its own ECX first).
//
//   uint32_t* __stdcall FUN_00429fd0(uint32_t* p);                // RET 4, no ECX; EAX = the final pointer p (all of EAX)
//
//   do { *p = p[1]; b = (uint8_t)p[1]; ++p; } while ((b & 1) == 0);     // `mov ecx,[eax+4] ; mov [eax],ecx ; mov cl,[eax+4] ; add eax,4 ; test cl,1 ; jz loop`
//   return p;                                                      // EAX = the advanced pointer
//
// The do-while runs at least once. The low byte is re-read from p[1] after the store to p[0] (a different dword, so the same value). Caller ignores the result.
// Verified in the function lab (tests/lab/FUN_00429fd0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t* __fastcall FUN_00429fd0(void* /*ecx*/, void* /*edx*/, uint32_t* p) {
    uint8_t b;
    do {
        p[0] = h2::rd<uint32_t>(p, 4);
        b = h2::rd<uint8_t>(p, 4);
        ++p;
    } while ((b & 1u) == 0u);
    return p;
}

} // namespace h2::impl
