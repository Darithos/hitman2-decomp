// ZPICOBJ_CameraFog_ClassInfo_init -- 0x004AE7D0 -- registers the ClassInfo of the ZPICOBJ sub-class "ZPICOBJ_CameraFog" through the extended ClassInfo constructor 0x00447B50.
//
//   uint32_t __cdecl ZPICOBJ_CameraFog_ClassInfo_init(void);   // no arguments, plain RET; EAX = the result of the 0x00447B50 call (last call before the RET)
//
// callThis(0x00447B50, ECX = 0x006AD3C0 (the static ClassInfo object), 13 stack dwords = RET 52):
//   0x00689D48 ("ZPICOBJ_CameraFog"), 0x76, 0, 0x00689D5C ("CameraFog"), 0x006859E0 ("ZPICOBJ"), 0, 0x15,
//   then a 16-byte struct passed by value {0x00447B40, 0, 0, 0} (4 dwords: the original builds it in `sub esp,0x10` and the pushes sit below it), then 0, then 0x004AEB30 (create routine).
// The pushes come BELOW the struct, so the first C argument is the last value pushed (0x00689D48) and the create routine pushed first is the 13th.
// The callee (RET 52) always returns its ECX (the ClassInfo object) in EAX (`mov eax,ecx` is its second instruction, no path writes EAX again): no partial-EAX exposure.
// ESI/EDI are saved and restored by the original (not visible to callers). ECX/EDX given by a hook stub are ignored.
// Verified in the function lab (tests/lab/ZPICOBJ_CameraFog_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZPICOBJ_CameraFog_ClassInfo_init(void* /*self*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x00447B50, reinterpret_cast<void*>(0x006AD3C0u),
                                  0x00689D48u,    // 1  name
                                  0x76u,          // 2  object size
                                  0u,             // 3
                                  0x00689D5Cu,    // 4  short name
                                  0x006859E0u,    // 5  parent name
                                  0u,             // 6
                                  0x15u,          // 7
                                  0x00447B40u,    // 8..11  the by-value struct
                                  0u,
                                  0u,
                                  0u,
                                  0u,             // 12
                                  0x004AEB30u);   // 13 create routine
}

} // namespace h2::impl
