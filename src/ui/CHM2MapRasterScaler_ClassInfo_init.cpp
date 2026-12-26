// CHM2MapRasterScaler_ClassInfo_init -- 0x0053E940 -- registers the runtime class info (CHM2MapRasterScaler) by calling the ClassInfo constructor 0x0042CE60 on the static object 0x006B01F4.
//
//   uint32_t __cdecl CHM2MapRasterScaler_ClassInfo_init(void);    // no arguments, plain RET; ECX/EDX at entry are ignored (the original overwrites ECX)
//
// EAX = whatever 0x0042CE60 (__thiscall, RET 28 = 7 stack dwords) returns: it is the last thing the original does before RET (the function is NOT void).
// The real callee returns the ClassInfo object (its ECX, 0x006B01F4) in EAX.
//
// callThis(0x0042CE60, 0x006B01F4, a1..a7) with, in C argument order (the original pushes them in reverse):
//   a1=0x00691BEC (class name) a2=0x18 (object size) a3=0x00684B2C ("ZSTDOBJ", the parent name) a4=0x00200431 (type id) a5=0 a6=0 a7=0x005426B0 (create routine)
// Nothing else is written or read. Verified in the function lab (tests/lab/CHM2MapRasterScaler_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall CHM2MapRasterScaler_ClassInfo_init(void* /*self*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x0042CE60, reinterpret_cast<void*>(0x006B01F4),
                                  0x00691BECu, 0x18u, 0x00684B2Cu, 0x00200431u, 0u, 0u, 0x005426B0u);
}

} // namespace h2::impl
