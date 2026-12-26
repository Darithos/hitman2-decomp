// ZLNKOBJ_StartAnim_ClassInfo_init -- 0x00460A30 -- registers the ClassInfo of "ZLNKOBJ_StartAnim" by calling the ClassInfo constructor 0x00447B50.
//
//   uint32_t __cdecl ZLNKOBJ_StartAnim_ClassInfo_init(void);   // no arguments, plain RET; EAX = the result of the 0x00447B50 call (last call before the RET, nothing overwrites it)
//
// callThis(0x00447B50, ECX = 0x006AB6F0 (the static ClassInfo object), 13 stack args):
//   name "ZLNKOBJ_StartAnim" (0x006863E4), 0x72, 0, "StartAnim" (0x006863F8), "ZLNKOBJ" (0x00686404), 0, 1,
//   a 16-byte record passed BY VALUE as four dwords { 0x00447B40, 0, 0, 0 }, 0, create routine 0x00460D10.
// The original builds the record in a 16-byte stack area (`sub esp,0x10`) and pushes the first dword it needs last; the callee RET 52 pops all 13 dwords.
// The function takes no arguments: ECX/EDX given by a hook stub are ignored (the table generator wants the (self, edx) pair).
// Verified in the function lab (tests/lab/ZLNKOBJ_StartAnim_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLNKOBJ_StartAnim_ClassInfo_init(void* /*self*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x00447B50, reinterpret_cast<void*>(0x006AB6F0u),
                                  0x006863E4u,    // class name string "ZLNKOBJ_StartAnim"
                                  0x72u,
                                  0u,
                                  0x006863F8u,    // "StartAnim"
                                  0x00686404u,    // "ZLNKOBJ"
                                  0u,
                                  1u,
                                  0x00447B40u,    // the by-value record: { 0x00447B40, 0, 0, 0 }
                                  0u,
                                  0u,
                                  0u,
                                  0u,
                                  0x00460D10u);   // create routine
}

} // namespace h2::impl
