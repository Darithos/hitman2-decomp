// ZScrollArea_ClassInfo_init -- 0x004C1870 -- startup function that fills in the static ClassInfo object of ZScrollArea by calling 0x0042CE60.
//
//   uint32_t __cdecl ZScrollArea_ClassInfo_init(void);   // plain RET, no arguments; ECX/EDX at entry are ignored (the original loads ECX itself);
//                                    // EAX = the result of the 0x0042CE60 call (the last call before the RET; nothing touches EAX after it)
//
//   0x0042CE60 is a __thiscall with this = 0x006ADF34 (the static ClassInfo) and 7 stack dwords (RET 28). In C argument order (lowest stack address first):
//     a1=0x0068AE94 (class name) a2=0xBD (size) a3=0x0068AE4C (parent name) a4=0x0010003B (flags) a5=0x0 a6=0x0 a7=0x004C28E0 (the create function)
// 0x0042CE60 writes EAX = ECX (`mov eax,ecx` as its second instruction, never changed afterwards, single RET 28) on its only path, so a plain callThis returns EAX = this
// exactly (full 32 bits); the lab scripts a random EAX to prove the full 32-bit pass-through. Verified in the function lab (tests/lab/ZScrollArea_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZScrollArea_ClassInfo_init(void* /*self*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x0042CE60, reinterpret_cast<const void*>(0x006ADF34u),
                                  0x0068AE94u, 0xBDu, 0x0068AE4Cu, 0x0010003Bu, 0u, 0u, 0x004C28E0u);
}

} // namespace h2::impl
