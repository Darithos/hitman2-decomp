// ZSPOTLIGHTSQUARE_ClassInfo_init -- 0x00442620 -- startup function that fills in the static ClassInfo object of ZSPOTLIGHTSQUARE by calling 0x0042CE60.
//
//   uint32_t __cdecl ZSPOTLIGHTSQUARE_ClassInfo_init(void);   // plain RET, no arguments; ECX/EDX at entry are ignored (the original loads ECX itself);
//                                    // EAX = the result of the 0x0042CE60 call (the last call before the RET; nothing touches EAX after it)
//
//   0x0042CE60 is a __thiscall with this = 0x006AB198 (the static ClassInfo) and 7 stack dwords (RET 28). In C argument order (lowest stack address first):
//     a1=0x006852EC (class name) a2=0x1C (size) a3=0x00684F84 (parent name) a4=0x00800020 (flags) a5=0x0 a6=0x0 a7=0x00444710 (the create function)
// 0x0042CE60 writes EAX = ECX (`mov eax,ecx` as its second instruction, never changed afterwards, single RET 28) on its only path, so a plain callThis returns EAX = this
// exactly (full 32 bits); the lab scripts a random EAX to prove the full 32-bit pass-through. Verified in the function lab (tests/lab/ZSPOTLIGHTSQUARE_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZSPOTLIGHTSQUARE_ClassInfo_init(void* /*self*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x0042CE60, reinterpret_cast<const void*>(0x006AB198u),
                                  0x006852ECu, 0x1Cu, 0x00684F84u, 0x00800020u, 0u, 0u, 0x00444710u);
}

} // namespace h2::impl
