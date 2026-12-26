// FUN_005c8d80 -- 0x005C8D80 -- store a source pointer and its float at +0x10, then hand the pointer ADVANCED BY 4 to FUN_005c9130 (tail jump) which copies the next three dwords.
//
//   uint32_t __thiscall FUN_005c8d80(void* this, const void* src);     // RET 4 (callers SaveBoundTrees 0x0045656F, LoadBoundTrees 0x00456757: `push src ; lea ecx,[..] ; call`); EAX = the tail callee's EAX
//
//   [this+0x14] = src ;
//   FLD float [src+0x10] ; FSTP float [this+0x10] ;                       // an FPU float copy (a signalling NaN comes out quiet): the original's instructions
//   return 0x005C9130(this, src + 4) ;                                    // `add eax,4 ; mov [esp+4],eax ; jmp 0x005C9130`: tail jump to a __thiscall RET 4 function ([this+4..0xC] = src[4..0xC]... = [src+4+0..8]),
//                                                                         // the callee's `ret 4` pops OUR argument and its EAX ([src+4+8], a full dword) is ours
//
// A direct tail `jmp` (not computed): `return h2::callThis<uint32_t>(...)` (R4). 0x005C9130 writes all of EAX (`mov eax,[eax+8]`). Order: the store to this+0x14 comes BEFORE the FLD read (src may alias this).
// Verified in the function lab (tests/lab/FUN_005c8d80.cpp; 0x005C9130 mocked at the jmp site). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005c8d80(void* self, void* /*edx*/, uint32_t src) {
    h2::wr<uint32_t>(self, 0x14, src);
    __asm {
        mov  eax, src
        fld  dword ptr [eax + 10h]
        mov  ecx, self
        fstp dword ptr [ecx + 10h]
    }
    return h2::callThis<uint32_t>(0x005C9130, self, src + 4u);
}

} // namespace h2::impl
