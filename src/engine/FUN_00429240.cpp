// FUN_00429240 -- 0x00429240 -- "is this geom in a group that has the 0x100000 flag": (PS2 hint: ForGroupsCheck(ZBaseGeom const*), zgroup.h). ~40 callers (FindGeom, RemoveGate, DrawVisibleGeomsRecur,
// AttachTreeGroupChilds, ZBOXGATEGROUP_vf082 ...): all `mov ecx,<geom> ; call 0x00429240 ; test eax,eax`.
//
//   uint32_t __thiscall FUN_00429240(void* this);               // plain RET, no stack argument; ECX is read first (`test ecx,ecx`); EAX = 0 or 1, all of EAX
//
//   if (this == 0) return 0;
//   p = [this+0x54];                                           // the geom's group record
//   flags = p ? *(uint32_t*)([p+0xC] + 0x23) : 0x200002;       // unaligned dword at +0x23 of the record's class descriptor; no group = the constant 0x200002 (bit 0x100000 clear)
//   return (flags & 0x100000) ? 1 : 0;                         // `mov eax,1` / `xor eax,eax`: the whole register
//
// Verified in the function lab (tests/lab/FUN_00429240.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00429240(void* self, void* /*edx*/) {
    if (self == nullptr) return 0u;
    uint32_t flags;
    void* const group = h2::rdp(self, 0x54);
    if (group != nullptr) {
        void* const cls = h2::rdp(group, 0xc);
        flags = h2::rd<uint32_t>(cls, 0x23);
    } else {
        flags = 0x200002u;
    }
    return (flags & 0x100000u) != 0u ? 1u : 0u;
}

} // namespace h2::impl
