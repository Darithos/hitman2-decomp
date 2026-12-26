// ZConditionList vtable slot 83 -- 0x0046B430 -- run the base initialiser, then look up a scene-com entry by name and store its geometry pointer in this+0x42.
//
//   uint32_t __thiscall ZConditionList_vf083(ZConditionList* this);       // plain RET; EAX = the result of 0x00424330 (GeomRefToPtr), which is also stored at this+0x42
//
// 0x0043E670(this);                                                      // __thiscall, no stack args; result ignored
// sys = [0x006A8C64];                                                    // g_pSysInterface (global POINTER, used unchecked)
// scene = 0x00422270(sys->0x98);                                         // GetSceneCom: `lea eax,[ecx+0x1C4B]`, so EAX is the sub-object address
// uint32_t local = 0;                                                    // one dword (`push ecx` + `mov [esp+8],0`): exactly 4 bytes of room
// scene.vf34(0x006864A8 /*ADDRESS of a global string*/, &local);         // vtable +0x88, __thiscall, 2 stack args (RET 8); result ignored
// sys = [0x006A8C64];                                                    // RE-READ after the calls
// r = 0x00424330(sys->0x98, local);                                      // __thiscall, 1 stack arg; local is RE-READ after the call that fills it
// *(uint32_t*)(this + 0x42) = r;                                         // unaligned dword store
// return r;                                                              // EAX still holds the result of the last call
// Callee-EAX: 0x00424330 is `mov ecx,[ecx+4]; jmp 0x00428470`; 0x00428470 returns the result of 0x00428400 only after `test eax,eax` (0 on that path, so full EAX = 0) or `mov eax,[eax+0x54]`
// (a full dword load): it writes ALL of EAX on every path, so a plain call keeps the result. 0x00422270 and 0x0043E670 results are not returned.
// Global read: 0x006A8C64 (pointer, twice). Verified in the function lab (tests/lab/ZConditionList_vf083.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZConditionList_vf083(void* self, void* /*edx*/) {
    h2::callThis<uint32_t>(0x0043E670, self);
    const void* const sys = h2::gp(0x006A8C64);
    const void* const scene = h2::callThis<void*>(0x00422270, h2::rdp(sys, 0x98));
    uint32_t local = 0;
    h2::vcall<uint32_t>(scene, 34, h2::gaddr(0x006864A8), &local);
    const void* const sys2 = h2::gp(0x006A8C64);
    const uint32_t r = h2::callThis<uint32_t>(0x00424330, h2::rdp(sys2, 0x98), local);
    h2::wr<uint32_t>(self, 0x42, r);
    return r;
}

} // namespace h2::impl
