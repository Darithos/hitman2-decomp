// ZGeomIf_addMethodDefinitions -- 0x0058A680 -- ZGeomIf::addMethodDefinitions(OpaqueMethodList_t& list) (zgeom_if.cpp): register the 46 script call methods of the
// geometry script interface (Script_GetPosition, Script_SetPosition, ... GetAngleBetweenObject in the PS2 twin) through registerCallMethod 0x0058A640, stopping as soon
// as the list's "enabled" byte list+0xC is 0 (it is re-read before every registration).
//
//   uint32_t __thiscall ZGeomIf::addMethodDefinitions(OpaqueMethodList_t& list);   // RET 4 (callers: four other addMethodDefinitions, e.g. 0x00588D75)
//
// for (fn : the 46 method addresses, in the original's order; some repeat) {
//     if (list.byte[0xC] == 0) return;                      // mov al,[esi+0xC] ; test al,al ; jz exit
//     this->registerCallMethod(fn);                          // 0x0058A640, __thiscall, one stack argument (RET 4); ECX = this (read on its overflow path: [ecx]+0x44)
// }
//
// EAX AT THE RET: `mov al,[list+0xC]` writes only AL, so the exit taken at the first test returns the CALLER's EAX with AL = 0 (`entryEax`: (entryEax & 0xFFFFFF00) | 0),
// an exit after k calls returns registerCallMethod's EAX with AL replaced by 0, and after the 46th call registerCallMethod's EAX in full. registerCallMethod writes all of
// EAX on every path (its first instruction is `mov eax,[0x006B6378]`; its overflow path ends with `mov eax,[0x006A8C88]`), so the plain callThis needs no EAX preload.
// Written as C++ (a loop over the method table; no x87, no EDX use, no leftover pushes). Verified in the function lab (tests/lab/ZGeomIf_addMethodDefinitions.cpp). Not hooked.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
constexpr uint32_t kZGeomIfMethods[46] = {
    0x0058B500, 0x0058B650, 0x0058BC60, 0x0058BD60, 0x0058BEA0, 0x0058B720, 0x0058D250, 0x0058D420, 0x0058CF60, 0x0058D0F0,
    0x0058C1A0, 0x0058C250, 0x0058BAC0, 0x0058B9A0, 0x0058BA30, 0x0058BB50, 0x0058C3C0, 0x0058C440, 0x0058C450, 0x0058D230,
    0x0058D240, 0x0058C460, 0x0058C520, 0x0058C520, 0x0058C610, 0x0058C610, 0x0058C610, 0x0058C740, 0x0058C870, 0x0058CC00,
    0x0058CCF0, 0x0058CE40, 0x0058C9C0, 0x0058CB10, 0x0058AAD0, 0x0058ABB0, 0x0058ABB0, 0x0058ACB0, 0x0058AD90, 0x0058AD90,
    0x0058AD90, 0x0058AEC0, 0x0058B020, 0x0058B1B0, 0x0058B370, 0x0058BFC0,
};
} // namespace

uint32_t __fastcall ZGeomIf_addMethodDefinitions(void* self, uint32_t entryEax, void* list) {
    uint32_t eax = entryEax;
    for (const uint32_t fn : kZGeomIfMethods) {
        const uint8_t enabled = h2::rd<uint8_t>(list, 0xC);
        eax = (eax & 0xFFFFFF00u) | enabled;                                // mov al,[esi+0xC]
        if (enabled == 0) return eax;
        eax = h2::callThis<uint32_t>(0x0058A640, self, fn);                 // registerCallMethod(fn)
    }
    return eax;
}

} // namespace h2::impl
