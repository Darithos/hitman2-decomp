// ZScriptSceneInterface_t_addMethodDefinitions -- 0x005804C0 -- scene_if.cpp: register the scene script interface's 44 call methods one after the other, stopping as soon
// as the byte [list+0xC] is zero (it is re-read before every registration; registerCallMethod may clear it on its overflow path).
//
//   uint32_t __thiscall ZScriptSceneInterface_t::addMethodDefinitions(OpaqueMethodList_t& list);   // RET 4; ECX = this, handed to every call (`mov edi,ecx` / `mov ecx,edi`;
//                                                                                                   // the first call uses the untouched entry ECX, the same value)
//
//   for (each of the 44 method addresses m, in the original's order) { if (!list[0xC]) break; registerCallMethod(m); }
//   No check of [list+0xC] follows the 44th call: its result is returned as is.
//   registerCallMethod 0x00580480: one stack argument, RET 4; it reads ECX (this) on its overflow path, so it is called as __thiscall. Its first instruction is
//   `mov eax,[0x006B5E60]`: it writes all of EAX on every path (no callee-EAX case).
//
// EAX AT THE RET: this function writes only AL (`mov al,[esi+0xC]`). On an early exit AL = 0 and bits 8..31 are the caller's EAX (no call made: `entryEax`, the second
// parameter) or the last registerCallMethod result; after all 44 calls EAX is the last call's result in full. Tracked in a local and returned in full.
// Written as C++ (loop over the original's method addresses; the pushed values are code addresses, checked against decomp\lab\005804C0.asm: 0x00582850 and 0x00582BE0 are
// each pushed twice, in a row, as in the original). No global touched directly.
// Size 995; no padding inside. Near sibling 0x0056CC10 (CLevelControl_if_addMethodDefinitions, other method list, other registerCallMethod).
// Verified in the function lab (tests/lab/ZScriptSceneInterface_t_addMethodDefinitions.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZScriptSceneInterface_t_addMethodDefinitions(void* self, uint32_t entryEax, void* list) {
    static const uint32_t kMethods[44] = {
        0x00582710u, 0x00582850u, 0x00582850u, 0x00582930u, 0x00582A20u, 0x00582B00u, 0x00582BE0u, 0x00582BE0u, 0x00582C90u, 0x00582D70u,
        0x00582E20u, 0x005825D0u, 0x00582500u, 0x005825B0u, 0x005808E0u, 0x005822E0u, 0x005823F0u, 0x005812F0u, 0x005813C0u, 0x005814B0u,
        0x00580AA0u, 0x00580B70u, 0x00580CA0u, 0x00580E70u, 0x00581020u, 0x005810E0u, 0x00581A10u, 0x00581BC0u, 0x00581DF0u, 0x00582120u,
        0x005816E0u, 0x00581740u, 0x005817A0u, 0x00581800u, 0x00581860u, 0x005818B0u, 0x00581900u, 0x00583270u, 0x005833F0u, 0x005834B0u,
        0x00583510u, 0x00582EE0u, 0x00582F40u, 0x005831E0u,
    };
    uint32_t eax = entryEax;
    for (int i = 0; i < 44; ++i) {
        const uint8_t on = h2::rd<uint8_t>(list, 0xC);
        eax = (eax & 0xFFFFFF00u) | on;
        if (on == 0) break;
        eax = h2::callThis<uint32_t>(0x00580480, self, kMethods[i]);
    }
    return eax;
}

} // namespace h2::impl
