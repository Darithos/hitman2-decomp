// ZWINGROUP_MouseGroup_ClassInfo_init -- 0x004BE2F0 -- startup function that fills in the static ClassInfo object of ZWINGROUP_MouseGroup by calling 0x00447B50.
//
//   uint32_t __cdecl ZWINGROUP_MouseGroup_ClassInfo_init(void);   // plain RET, no arguments; EAX = the result of the 0x00447B50 call (the last instruction that writes EAX before the RET)
//
//   0x00447B50 is a __thiscall with this = 0x006ADCC8 (the static ClassInfo) and 13 stack dwords (RET 52). Stack layout, lowest address first (= C argument order):
//     0x0068AE28, 0x72, 0, 0x0068AE40, 0x0068AA9C, 1, 5,
//     a 16-byte record passed by value { 0x00447B40, 0, 0, 0 },  0,  0x004BE500
//
// The 16-byte record is fully written by the original before the call (all four dwords), so it is reproduced as four explicit dwords. ESI/EDI are saved and restored by
// the original; ECX/EDX at entry are ignored. Verified in the function lab (tests/lab/ZWINGROUP_MouseGroup_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZWINGROUP_MouseGroup_ClassInfo_init(void* /*ecx*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x00447B50, reinterpret_cast<const void*>(0x006ADCC8),
                                  0x0068AE28u, 0x00000072u, 0u, 0x0068AE40u, 0x0068AA9Cu, 1u, 5u,
                                  0x00447B40u, 0u, 0u, 0u,
                                  0u, 0x004BE500u);
}

} // namespace h2::impl
