// ZLanguageVersion_ClassInfo_init -- 0x0054A740 -- registers the ClassInfo of ZLanguageVersion by calling the ClassInfo constructor 0x0042CE60.
//
//   uint32_t __cdecl ZLanguageVersion_ClassInfo_init(void);   // no arguments, plain RET; EAX = the result of the 0x0042CE60 call (last call before the RET)
//
// callThis(0x0042CE60, ECX = 0x006B0450 (the static ClassInfo object), 7 stack args):
//   name 0x006923FC, size 0x5C, parent name 0x00684BE4, type id 0x0010042E, 0, 0, create routine 0x0054A790.
// The callee (RET 28) ends with `mov eax,ecx ... ret 0x1C` on its only path, so it writes ALL of EAX (the ClassInfo object); no entry-EAX dependence.
// ECX/EDX given by a hook stub are ignored (the table generator wants the (self, edx) pair).
// Verified in the function lab (tests/lab/ZLanguageVersion_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLanguageVersion_ClassInfo_init(void* /*self*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x0042CE60, reinterpret_cast<void*>(0x006B0450u),
                                  0x006923FCu,    // name
                                  0x5Cu,          // object size
                                  0x00684BE4u,    // parent name
                                  0x0010042Eu,    // type id
                                  0u,
                                  0u,
                                  0x0054A790u);   // create routine
}

} // namespace h2::impl
