// ZWINDOW_ControlsMenu_ClassInfo_init -- 0x0054F140 -- startup function that fills in the static ClassInfo object of ZWINDOW_ControlsMenu by calling 0x00447B50.
//
//   uint32_t __cdecl ZWINDOW_ControlsMenu_ClassInfo_init(void);   // plain RET, no arguments; ECX/EDX at entry are ignored; EAX = the result of the 0x00447B50 call (the last instruction before the RET)
//
//   0x00447B50 is a __thiscall with this = 0x006B0800 (the static ClassInfo) and 13 stack dwords (RET 52). Stack layout, lowest address first:
//     "ZWINDOW_ControlsMenu" (0x00692CC8), 0xC1, 0, "ControlsMenu" (0x00692CE0), "ZWINDOW" (0x0068AF08), 0, 0x125,
//     a 16-byte record passed by value { 0x00447B40, 0, 0, 0 },  0,  Routine_ZWINDOW_ControlsMenu (0x00551F20)
//
// The 16-byte record is fully written by the original before the call (all four dwords), so it is reproduced as four explicit dwords.
// ESI/EDI are saved and restored by the original; EAX is untouched after the call, so the function is NOT void.
// Verified in the function lab (tests/lab/ZWINDOW_ControlsMenu_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZWINDOW_ControlsMenu_ClassInfo_init(void* /*ecx*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x00447B50, reinterpret_cast<const void*>(0x006B0800),
                                  0x00692CC8u, 0x000000C1u, 0u, 0x00692CE0u, 0x0068AF08u, 0u, 0x00000125u,
                                  0x00447B40u, 0u, 0u, 0u,
                                  0u, 0x00551F20u);
}

} // namespace h2::impl
