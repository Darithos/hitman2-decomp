// ZBoneModifyBase_ResetBlendBones -- 0x006138E0 -- (zbonemodifybase.cpp) zeroes the dword at +0x1C of each of this->count 0x24-byte entries of a geometry's draw-entry table.
//
//   uint32_t __thiscall ZBoneModifyBase::ResetBlendBones(void* this, const void* lnk);      // RET 4; ECX = this (kept in ESI); one stack argument
//
//   geom = [lnk+8]; if (word [geom+0x5A] == 0) return geom;                                         // EAX = geom (the loaded pointer) on this path
//   sys = [[0x006643D8]] (.rdata cell holding &g_pSysInterface; g_pSysInterface is read through it, unchecked);
//   e = GetDrawEntry(0x00618C80, __thiscall RET 4, ECX = [[sys+0x170C]+0xB1], arg = geom)             // 54-byte callee, writes the whole EAX on its only path (so a plain call is exact)
//   if (e == 0) return 0;  base = [e+0x18];  if (base == 0) return e;                                  // EAX = the call result
//   n = [this+9] (unaligned dword); p = base + n*0x30; if (n == 0) return p;                           // `lea eax,[edx+edx*2] ; shl eax,4 ; add eax,ecx`
//   p += 0x1C; for (i = 0; ; ) { [p] = 0; n = [this+9] (re-read each time); p += 0x24; ++i; if (i == n) break; }   return p;   // EAX = the walking pointer after the loop
//
// pad 0061392A(6 bytes, skipped): the filler `lea ebx,[ebx]` sits before the loop head 0x00613930; executed once in the original (falls through), not reproduced here.
// No SEH. Globals: 0x006643D8 (.rdata constant, read with g<>) and g_pSysInterface 0x006A8C64 (read once; pointer fixture in the lab). Convention checked from the asm and the callers
// (ClassCommand-family callers push one pointer and `mov ecx,this ; call`). The PS2 twin (ZBoneModifyBase::ResetBlendBones(ZLNKOBJ const*)) has the same shape.
// Verified in the function lab (tests/lab/ZBoneModifyBase_ResetBlendBones.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZBoneModifyBase_ResetBlendBones(void* self, void* /*edx*/, void* lnk) {
    void* const geom = h2::rdp(lnk, 8);
    if (h2::rd<uint16_t>(geom, 0x5A) == 0) return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(geom));
    void* const sys = h2::gp(h2::g<uint32_t>(0x006643D8));
    void* const drawMgr = h2::rdp(h2::rdp(sys, 0x170C), 0xB1);
    const uint32_t e = h2::callThis<uint32_t>(0x00618C80, drawMgr, geom);
    if (e == 0) return 0u;
    const uint32_t base = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(e)), 0x18);
    if (base == 0) return e;
    uint32_t n = h2::rd<uint32_t>(self, 9);
    uint32_t p = base + n * 0x30u;
    if (n == 0) return p;
    p += 0x1C;
    uint32_t i = 0;
    do {
        h2::wr<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(p)), 0, 0u);
        n = h2::rd<uint32_t>(self, 9);
        p += 0x24;
        ++i;
    } while (i != n);
    return p;
}

} // namespace h2::impl
