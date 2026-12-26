// ZBoxPrimitive_LevelControl01_ClassInfo_init -- 0x004F8F60 -- startup function that fills in the static ClassInfo object of ZBoxPrimitive_LevelControl01 by calling 0x00447B50.
//
//   uint32_t __cdecl ZBoxPrimitive_LevelControl01_ClassInfo_init(void);   // plain RET, no arguments; EAX = the result of the 0x00447B50 call (the last call before the RET; POP EDI/ESI do not touch EAX)
//
//   0x00447B50 is a __thiscall with this = 0x006AF088 (the static ClassInfo) and 13 stack dwords (RET 52). Stack layout, lowest address first (= C argument order):
//     0x0068C6BC (name), 0x3C4 (size), 0, 0x0068C6DC, 0x00685A20 (parent name "ZBoxPrimitive"), 0, 0x177,
//     a 16-byte record passed by value { 0x00447B40, 0, 0, 0 },  0,  create routine 0x004F97E0
//
// The 16-byte record is built on the stack by the original (`sub esp,0x10 ; mov edi,esp`, then [edi]=0x447B40, [+4]=0, [+8]=0, [+0xC]=esi=0, all four written before the call), so it is
// reproduced as four explicit dwords. ESI/EDI are saved and restored by the original (callee-saved: nothing for the caller to see). 0x00447B50 writes EAX = ECX (`mov eax,ecx` as its
// second instruction, never changed afterwards, single RET 0x34) on its only path; the lab scripts a random EAX to prove the full 32-bit pass-through.
// Verified in the function lab (tests/lab/ZBoxPrimitive_LevelControl01_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZBoxPrimitive_LevelControl01_ClassInfo_init(void* /*self*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x00447B50, reinterpret_cast<const void*>(0x006AF088u),
                                  0x0068C6BCu, 0x3C4u, 0u, 0x0068C6DCu, 0x00685A20u, 0u, 0x177u,
                                  0x00447B40u, 0u, 0u, 0u,
                                  0u, 0x004F97E0u);
}

} // namespace h2::impl
