// ZGEOM_BoundDeactivateRegister_ClassInfo_init -- 0x004998D0 -- startup function that fills in the static ClassInfo object of ZGEOM_BoundDeactivateRegister by calling 0x00447B50.
//
//   uint32_t __cdecl ZGEOM_BoundDeactivateRegister_ClassInfo_init(void);   // plain RET, no arguments; EAX = the result of the 0x00447B50 call (the last instruction before the RET)
//
//   0x00447B50 is a __thiscall with this = 0x006AC8F0 (the static ClassInfo) and 13 stack dwords (RET 52). C argument order (the original pushes them in reverse):
//     0x00689018, 0x72, 0, 0x00689038, 0x00684D44 ("ZGEOM"), 0x2774, 0x1,
//     a 16-byte record passed by value { 0x00447B40, 0, 0, 0 },  0,  0x0049C2B0 (the create routine)
//
// The 16-byte record is fully written by the original before the call (all four dwords: EAX, ECX, EDX and ESI=0), so it is reproduced as four explicit dwords.
// ESI/EDI are saved and restored by the original; EAX is untouched after the call, so the function is NOT void.
// The callee 0x00447B50 starts with `mov eax, ecx` and never writes EAX again (it returns the ClassInfo object), so its EAX is always fully written on every path:
// a plain call is enough (no entryEax / preload thunk).
// Verified in the function lab (tests/lab/ZGEOM_BoundDeactivateRegister_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGEOM_BoundDeactivateRegister_ClassInfo_init(void* /*ecx*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x00447B50, reinterpret_cast<const void*>(0x006AC8F0),
                                  0x00689018u, 0x00000072u, 0u, 0x00689038u, 0x00684D44u, 0x00002774u, 0x00000001u,
                                  0x00447B40u, 0u, 0u, 0u,
                                  0u, 0x0049C2B0u);
}

} // namespace h2::impl
