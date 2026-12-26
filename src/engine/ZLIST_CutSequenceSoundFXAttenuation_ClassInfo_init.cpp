// ZLIST_CutSequenceSoundFXAttenuation_ClassInfo_init -- 0x00495DA0 -- registers the ClassInfo of "ZLIST_CutSequenceSoundFXAttenuation" by calling the ClassInfo constructor 0x00447B50.
//
//   uint32_t __cdecl ZLIST_CutSequenceSoundFXAttenuation_ClassInfo_init(void);   // no arguments, plain RET; EAX = the result of the 0x00447B50 call (last call before the RET, nothing overwrites it)
//
// callThis(0x00447B50, ECX = 0x006AC398 (the static ClassInfo object), 13 stack args):
//   name "ZLIST_CutSequenceSoundFXAttenuation" (0x00688B7C), 0x97, 0, "CutSequenceSoundFXAttenuation" (0x00688BA0), "ZLIST" (0x00685398), 1, 0x13,
//   a 16-byte record passed BY VALUE as four dwords { 0x00447B40, 0, 0, 0 }, 0, create routine 0x004974F0.
// The original builds the record in a 16-byte stack area (`sub esp,0x10`) and pushes the first dword it needs last; the callee RET 52 pops all 13 dwords.
// The function takes no arguments: ECX/EDX given by a hook stub are ignored (the table generator wants the (self, edx) pair).
// Verified in the function lab (tests/lab/ZLIST_CutSequenceSoundFXAttenuation_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLIST_CutSequenceSoundFXAttenuation_ClassInfo_init(void* /*self*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x00447B50, reinterpret_cast<void*>(0x006AC398u),
                                  0x00688B7Cu,    // class name string "ZLIST_CutSequenceSoundFXAttenuation"
                                  0x97u,
                                  0u,
                                  0x00688BA0u,    // "CutSequenceSoundFXAttenuation"
                                  0x00685398u,    // "ZLIST"
                                  1u,
                                  0x13u,
                                  0x00447B40u,    // the by-value record: { 0x00447B40, 0, 0, 0 }
                                  0u,
                                  0u,
                                  0u,
                                  0u,
                                  0x004974F0u);   // create routine
}

} // namespace h2::impl
