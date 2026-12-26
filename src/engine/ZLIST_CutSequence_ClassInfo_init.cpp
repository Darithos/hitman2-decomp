// ZLIST_CutSequence_ClassInfo_init -- 0x0048FD40 -- startup function that fills in the static ClassInfo object of ZLIST_CutSequence by calling 0x00447B50.
//
//   uint32_t __cdecl ZLIST_CutSequence_ClassInfo_init(void);    // plain RET, no arguments; EAX = the result of the 0x00447B50 call (the last instruction before the RET)
//
//   0x00447B50 is a __thiscall with this = 0x006AC618 (the static ClassInfo) and 13 stack dwords (RET 52). Stack layout, lowest address first:
//     "ZLIST_CutSequence" (0x00688674), 0x81, 0, "CutSequence" (0x00688688), "ZLIST" (0x00685398), 1, 0x25,
//     a 16-byte record passed by value { 0x00447B40, 0, 0, 0 },  0,  the routine at 0x00497370
//   (the sixth dword is the literal 1 here: the other ZLIST_*_ClassInfo_init functions push 0 at that position)
//
// The 16-byte record is fully written by the original before the call (all four dwords), so it is reproduced as four explicit dwords.
// Verified in the function lab (tests/lab/ZLIST_CutSequence_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLIST_CutSequence_ClassInfo_init(void* /*ecx*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x00447B50, reinterpret_cast<const void*>(0x006AC618),
                                  0x00688674u, 0x00000081u, 0u, 0x00688688u, 0x00685398u, 1u, 0x25u,
                                  0x00447B40u, 0u, 0u, 0u,
                                  0u, 0x00497370u);
}

} // namespace h2::impl
