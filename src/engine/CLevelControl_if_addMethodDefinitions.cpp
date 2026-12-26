// CLevelControl_if_addMethodDefinitions -- 0x0056CC10 -- levelcontrol_if.cpp: register the level-control script interface's 45 call methods one after the other, stopping
// as soon as the byte [list+0xC] is zero (it is re-read before every registration; registerCallMethod may clear it on its overflow path).
//
//   uint32_t __thiscall CLevelControl_if::addMethodDefinitions(OpaqueMethodList_t& list);   // RET 4; ECX = this, handed to every call (`mov edi,ecx` / `mov ecx,edi`;
//                                                                                          // the first call uses the untouched entry ECX, the same value)
//
//   for (each of the 45 method addresses m, in the original's order) { if (!list[0xC]) break; registerCallMethod(m); }
//   No check of [list+0xC] follows the 45th call: its result is returned as is.
//   registerCallMethod 0x0056CBD0: one stack argument, RET 4; it reads ECX (this) on its overflow path, so it is called as __thiscall. Its first instruction is
//   `mov eax,[0x006B5958]`: it writes all of EAX on every path (no callee-EAX case).
//
// EAX AT THE RET: this function writes only AL (`mov al,[esi+0xC]`). On an early exit AL = 0 and bits 8..31 are the caller's EAX (no call made: `entryEax`, the second
// parameter) or the last registerCallMethod result; after all 45 calls EAX is the last call's result in full. Tracked in a local and returned in full.
// Written as C++ (loop over the original's method addresses; the pushed values are code addresses, checked against decomp\lab\0056CC10.asm: 0x0056EB60 is pushed twice,
// in a row, as in the original). No global touched directly.
// Size 1018; no padding inside. Near sibling 0x005804C0 (ZScriptSceneInterface_t_addMethodDefinitions, other method list, other registerCallMethod).
// Verified in the function lab (tests/lab/CLevelControl_if_addMethodDefinitions.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CLevelControl_if_addMethodDefinitions(void* self, uint32_t entryEax, void* list) {
    static const uint32_t kMethods[45] = {
        0x0056D080u, 0x0056D120u, 0x0056D1C0u, 0x0056D1E0u, 0x0056D200u, 0x0056D220u, 0x0056D240u, 0x0056D260u, 0x0056D350u, 0x0056D490u,
        0x0056D6D0u, 0x0056D820u, 0x0056D9C0u, 0x0056DB70u, 0x0056DD20u, 0x0056E0C0u, 0x0056E1F0u, 0x0056E330u, 0x0056E460u, 0x0056E590u,
        0x0056E6C0u, 0x0056E7F0u, 0x0056E8B0u, 0x0056DED0u, 0x0056E990u, 0x0056EA90u, 0x0056EC10u, 0x0056EB60u, 0x0056EB60u, 0x0056ECA0u,
        0x0056ED60u, 0x0056ED80u, 0x0056EE40u, 0x0056EF90u, 0x0056F110u, 0x0056F210u, 0x0056F160u, 0x0056F470u, 0x0056F520u, 0x0056F810u,
        0x0056F8C0u, 0x0056F8D0u, 0x0056FE50u, 0x0056FEB0u, 0x0056FF50u,
    };
    uint32_t eax = entryEax;
    for (int i = 0; i < 45; ++i) {
        const uint8_t on = h2::rd<uint8_t>(list, 0xC);
        eax = (eax & 0xFFFFFF00u) | on;
        if (on == 0) break;
        eax = h2::callThis<uint32_t>(0x0056CBD0, self, kMethods[i]);
    }
    return eax;
}

} // namespace h2::impl
