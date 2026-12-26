// ZBoxPrimitive_LevelControl32b_ClassInfo_init -- 0x004FCA60 -- startup function that fills in the static ClassInfo object of ZBoxPrimitive_LevelControl32b by calling the ClassInfo constructor 0x00447B50.
//
//   uint32_t __cdecl ZBoxPrimitive_LevelControl32b_ClassInfo_init(void);   // plain RET, no arguments; ECX/EDX at entry are ignored; EAX = the result of the 0x00447B50 call (the last instruction before the POPs and RET)
//
//   0x00447B50 is a __thiscall with this = 0x006AF458 (the static ClassInfo) and 13 stack dwords (RET 52). Stack layout, lowest address first (= C argument order):
//     "ZBoxPrimitive_LevelControl32b" (0x0068CF08), 0x267, 0, "LevelControl32b" (0x0068CF28), "ZBoxPrimitive" (0x00685A20), 0, 0x177,
//     a 16-byte record passed by value { 0x00447B40, 0, 0, 0 },  0,  Routine_ZBoxPrimitive_LevelControl32b (0x004FCC80)
//
// The 16-byte record is built on the stack by the original and all four dwords are written before the call (EDI = ESP, [EDI]=0x447B40, [+4]=[+8]=[+0xC]=0), so it is
// reproduced as four explicit dwords. ESI/EDI are saved and restored by the original (callee-saved: nothing for the caller to see). The callee 0x00447B50 starts with
// `mov eax,ecx`, has a single RET 0x34 and never writes EAX again, so on EVERY path it leaves its `this` (0x006AF458) in the full EAX: returning the call's result (the original
// does nothing after the call but POP EDI / POP ESI / RET) is exact, no entry-EAX preload needed. The lab scripts a random EAX to prove the full 32-bit pass-through.
// Verified in the function lab (tests/lab/ZBoxPrimitive_LevelControl32b_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZBoxPrimitive_LevelControl32b_ClassInfo_init(void* /*ecx*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x00447B50, reinterpret_cast<const void*>(0x006AF458),
                                  0x0068CF08u, 0x267u, 0u, 0x0068CF28u, 0x00685A20u, 0u, 0x177u,
                                  0x00447B40u, 0u, 0u, 0u,
                                  0u, 0x004FCC80u);
}

} // namespace h2::impl
