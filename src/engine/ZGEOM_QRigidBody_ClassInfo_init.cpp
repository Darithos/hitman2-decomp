// ZGEOM_QRigidBody_ClassInfo_init -- 0x004E3F30 -- startup function that fills in the static ClassInfo object of ZGEOM_QRigidBody by calling 0x00447B50.
//
//   uint32_t __cdecl ZGEOM_QRigidBody_ClassInfo_init(void);   // plain RET, no arguments; EAX = the result of the 0x00447B50 call (the last instruction before the RET)
//
//   0x00447B50 is a __thiscall with this = 0x006AECD0 (the static ClassInfo) and 13 stack dwords (RET 52). Stack layout, lowest address first:
//     "ZGEOM_QRigidBody" (0x006879A4), 0x00000181, 0, "QRigidBody" (0x00687E1C), "ZGEOM" (0x00684D44), 0x00000000, 0x00000037,
//     a 16-byte record passed by value { 0x00447B40, 0, 0, 0 },  0,  Routine_ZGEOM_QRigidBody (0x004E9560)
//
// The 16-byte record is fully written by the original before the call (all four dwords), so it is reproduced as four explicit dwords.
// ESI/EDI are saved and restored by the original; EAX is untouched after the call, so the function is NOT void.
// The callee ends in `mov eax, ecx` (it returns the ClassInfo object) on its only path, so its EAX is always fully written (no entry-EAX preload needed).
// Verified in the function lab (tests/lab/ZGEOM_QRigidBody_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGEOM_QRigidBody_ClassInfo_init(void* /*ecx*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x00447B50, reinterpret_cast<const void*>(0x006AECD0),
                                  0x006879A4u, 0x00000181u, 0u, 0x00687E1Cu, 0x00684D44u, 0x00000000u, 0x00000037u,
                                  0x00447B40u, 0u, 0u, 0u,
                                  0u, 0x004E9560u);
}

} // namespace h2::impl
