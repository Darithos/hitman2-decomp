// ZParticleTemplate_ParticleTemplateColorScale_ClassInfo_init -- 0x004475F0 -- registers the ClassInfo "ParticleTemplateColorScale" (parent "ZParticleTemplate") by calling the
// ClassInfo constructor 0x00447B50.
//
//   uint32_t __cdecl ZParticleTemplate_ParticleTemplateColorScale_ClassInfo_init(void);   // no arguments, plain RET; EAX = the result of the 0x00447B50 call (last call before the RET)
//
// callThis(0x00447B50, ECX = 0x006AB288 (the static ClassInfo object), 13 stack args), RET 0x34, in the original's push order the C arguments are:
//   name 0x006855D0 ("ZParticleTemplate_ParticleTemplateColorScale"), size 0x72, 0, class name 0x00685600 ("ParticleTemplateColorScale"), parent name 0x00685554 ("ZParticleTemplate"),
//   0, 1, then a by-value 16-byte struct {0x00447B40, 0, 0, 0} (built with `sub esp,0x10` and four stores), 0, create routine 0x00447AD0.
// The callee starts with `mov eax,ecx` and returns the ClassInfo object (its ECX) in EAX, i.e. it always writes the whole EAX; we return that result as the original does.
// ECX/EDX given by a hook stub are ignored (the table generator wants the (self, edx) pair).
// Verified in the function lab (tests/lab/ZParticleTemplate_ParticleTemplateColorScale_ClassInfo_init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZParticleTemplate_ParticleTemplateColorScale_ClassInfo_init(void* /*self*/, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x00447B50, reinterpret_cast<void*>(0x006AB288u),
                                  0x006855D0u,    // name
                                  0x72u,          // object size
                                  0u,
                                  0x00685600u,    // class name
                                  0x00685554u,    // parent name
                                  0u,
                                  1u,
                                  0x00447B40u,    // the by-value struct: 4 dwords, in memory order
                                  0u,
                                  0u,
                                  0u,
                                  0u,
                                  0x00447AD0u);   // create routine
}

} // namespace h2::impl
