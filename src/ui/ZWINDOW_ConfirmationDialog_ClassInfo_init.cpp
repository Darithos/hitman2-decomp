// ZWINDOW_ConfirmationDialog_ClassInfo_init -- 0x00543530 -- startup function that fills in the static ClassInfo object of ZWINDOW_ConfirmationDialog by calling 0x00447B50.
//
//   uint32_t __cdecl ZWINDOW_ConfirmationDialog_ClassInfo_init(void);   // plain RET, no arguments; ECX/EDX at entry are ignored; EAX = the result of the 0x00447B50 call (the last instruction before the RET)
//
//   0x00447B50 is a __thiscall with this = 0x006B0308 (the static ClassInfo) and 13 stack dwords (RET 52). Stack layout, lowest address first:
//     "ZWINDOW_ConfirmationDialog" (0x00691DA0), 0xA0, 0, "ConfirmationDialog" (0x006909D4), "ZWINDOW" (0x0068AF08), 0, 0x127,
//     a 16-byte record passed by value { 0x00447B40, 0, 0, 0 },  0,  Routine_ZWINDOW_ConfirmationDialog (0x00545560)
//
// The 16-byte record is fully written by the original before the call (all four dwords), so it is reproduced as four explicit dwords.
// ESI/EDI are saved and restored by the original; EAX is untouched after the call, so the function is NOT void.
// Verified in the function lab (tests/lab/ZWINDOW_ConfirmationDialog_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZWINDOW_ConfirmationDialog_ClassInfo_init(void* /*ecx*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x00447B50, reinterpret_cast<const void*>(0x006B0308),
                                  0x00691DA0u, 0x000000A0u, 0u, 0x006909D4u, 0x0068AF08u, 0u, 0x00000127u,
                                  0x00447B40u, 0u, 0u, 0u,
                                  0u, 0x00545560u);
}

} // namespace h2::impl
