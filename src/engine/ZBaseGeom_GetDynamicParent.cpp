// ZBaseGeom::GetDynamicParent -- 0x005BF250 -- the dynamic parent geometry of this object: when the object has the "dynamic" control bit and a non-zero room-list number, the matching
// 0x70-byte element of the engine's geometry table; otherwise null.
//
//   void* __thiscall ZBaseGeom_GetDynamicParent(void* this);       // plain RET, no stack argument (callers 0x00440204, 0x0052C56C ...: `mov ecx,[eax+8] ; call`, EAX read); EAX = the element or 0
//
//   if (([this+0x3C] & 0x40000000) != 0 && (uint16_t)[this+0x5C] != 0) {
//       sys = [[0x006643D8]];                          // 0x006643D8 (.rdata) holds the ADDRESS of g_pSysInterface (0x006A8C64); sys = its value (read unchecked)
//       tab = [[sys+0x98]+4];                          //   the engine object at sys+0x98, its table object at +4
//       base = tab->vf19();                            // call [vt+0x4C], NO stack argument (the other users of this pattern, 0x005BB070/0x005BB0A0/0x005BF190, push none); ECX = tab
//       return base + (uint16_t)[this+0x5C] * 0x70 - 0x70;      // movzx + imul 0x70 + lea: 32-bit wrap; the word is RE-READ after the call
//   }
//   return 0;                                          // `xor eax,eax`
//
// Limit: the class of `tab` (the object at engine+4) was not identified, so slot 19 is ASSUMED to be an argument-less getter returning the table base in EAX (the result is only used
// arithmetically, in full; the call pushes nothing). Globals: 0x006A8C64 (g_pSysInterface, read, a pointer; the lab uses the sysif fixture), reached through the .rdata cell 0x006643D8.
// Verified in the function lab (tests/lab/ZBaseGeom_GetDynamicParent.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall ZBaseGeom_GetDynamicParent(void* self, void* /*edx*/) {
    if ((h2::rd<uint32_t>(self, 0x3C) & 0x40000000u) != 0u && h2::rd<uint16_t>(self, 0x5C) != 0u) {
        void* const sys = h2::gp(h2::g<uint32_t>(0x006643D8));
        void* const eng = h2::rdp(sys, 0x98);
        void* const tab = h2::rdp(eng, 4);
        const uint32_t base = h2::vcall<uint32_t>(tab, 19);
        return base + static_cast<uint32_t>(h2::rd<uint16_t>(self, 0x5C)) * 0x70u - 0x70u;
    }
    return 0u;
}

} // namespace h2::impl
