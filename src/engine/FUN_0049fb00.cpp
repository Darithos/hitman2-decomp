// FUN_0049fb00 -- 0x0049FB00 -- pointeroptions.cpp: the "options changed" notification of a pointer-options class (RET 4, one argument: an object with a virtual lookup, slot 39): look the option
// name 0x006895D8 up in the argument object; when its value equals the string at this+0x7A (0x00619070 returns 0) tell the geoms referenced at this+0x7E and this+0x82 about it
// (virtual slot 72 of each geom) and clear the "loaded" byte this+0x90 when this+0x8A is non-zero.
//
//   uint32_t __thiscall FUN_0049fb00(void* this, void* options);      // RET 4; EAX = 1 on every path (`mov eax,1`)
//
//   v = options->vf39(0x006895D8, 2);                                  // call [eax+0x9C], 2 stack args (receiver = the argument object, class unknown: `receiver unknown slot 39`)
//   if (v == 0) return 1;
//   if (0x00619070(v, [this+0x7A]) != 0) return 1;                     // __cdecl, 2 stack args (`add esp,8`), plain RET
//   if (g1 = 0x00424330([g_pSysInterface+0x98], [this+0x7E])) g1->vf72(g1, zero-extended word[this+0x86], [this+0x6E]);     // call [edx+0x120]: ZGEOM slot 72 = 0x0043E420, RET 0xC, 3 args
//   if (g2 = 0x00424330([g_pSysInterface+0x98] (re-read), [this+0x82])) g2->vf72(g2, zero-extended word[this+0x88], [this+0x6E]);
//   if ([this+0x8A] != 0) byte[this+0x90] = 0;
//   return 1;
//
// All results are dead (EAX is set by `mov eax,1` on every path), so the callee-EAX rule does not apply. The global is read before each GeomRefToPtr call, as in the original; [this+0x6E] is re-read
// for each slot-72 call. Verified in the function lab (tests/lab/FUN_0049fb00.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0049fb00(void* self, void* /*edx*/, void* options) {
    const uint32_t v = h2::vcall<uint32_t>(options, 39, 0x006895D8u, 2u);
    if (v == 0) return 1u;
    const uint32_t name = h2::rd<uint32_t>(self, 0x7A);
    if (h2::callCdecl<uint32_t>(0x00619070, v, name) != 0) return 1u;
    const uint32_t r1 = h2::rd<uint32_t>(self, 0x7E);
    const uint32_t g1 = h2::callThis<uint32_t>(0x00424330, h2::rdp(h2::gp(0x006A8C64), 0x98), r1);
    if (g1 != 0) {
        const uint32_t owner = h2::rd<uint32_t>(self, 0x6E);
        h2::vcall<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(g1)), 72, g1, static_cast<uint32_t>(h2::rd<uint16_t>(self, 0x86)), owner);
    }
    const uint32_t r2 = h2::rd<uint32_t>(self, 0x82);
    const uint32_t g2 = h2::callThis<uint32_t>(0x00424330, h2::rdp(h2::gp(0x006A8C64), 0x98), r2);
    if (g2 != 0) {
        const uint32_t owner = h2::rd<uint32_t>(self, 0x6E);
        h2::vcall<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(g2)), 72, g2, static_cast<uint32_t>(h2::rd<uint16_t>(self, 0x88)), owner);
    }
    if (h2::rd<uint32_t>(self, 0x8A) != 0) h2::wr<uint8_t>(self, 0x90, 0);
    return 1u;
}

} // namespace h2::impl
