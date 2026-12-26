// ZScriptSoundInterface_t_addMethodDefinitions -- 0x00583960 -- sound_if.cpp: register the sound script interface's 19 call methods one after the other, stopping as soon as
// the byte [list+0xC] is zero (it is re-read before every registration; registerCallMethod may clear it on its overflow path).
//
//   uint32_t __thiscall ZScriptSoundInterface_t::addMethodDefinitions(OpaqueMethodList_t& list);   // RET 4; ECX = this, handed to every call (`mov edi,ecx` / `mov ecx,edi`)
//
//   for (each of the 19 method addresses m, in the original's order) { if (!list[0xC]) break; registerCallMethod(m); }
//   registerCallMethod 0x00583920: one stack argument, RET 4; it reads ECX (this) on its overflow path, so it is called as __thiscall. Its first instruction is
//   `mov eax,[0x006B5F30]`: it writes all of EAX on every path (no callee-EAX case).
//
// EAX AT THE RET: this function writes only AL (`mov al,[esi+0xC]`). On an early exit AL = 0 and bits 8..31 are the caller's EAX (no call made: `entryEax`, the second
// parameter) or the last registerCallMethod result; after all 19 calls EAX is the last call's result in full. Tracked in a local and returned in full.
// Written as C++ (loop over the original's method addresses; the pushed values are code addresses, checked against decomp\lab\00583960.asm). No global touched directly.
// Size 420; no padding inside. Sibling of ZScriptDialogInterface_t_addMethodDefinitions 0x0057A560 (set 0057A560: the same instruction sequence, only the operands at the 19 pushed method addresses and the 19 registrar call targets differ),
// generated from it by script.
// Verified in the function lab (tests/lab/ZScriptSoundInterface_t_addMethodDefinitions.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZScriptSoundInterface_t_addMethodDefinitions(void* self, uint32_t entryEax, void* list) {
    static const uint32_t kMethods[19] = {
        0x00583B40u, 0x00583C70u, 0x00583DC0u, 0x00583E70u, 0x00584000u, 0x00584220u, 0x005831E0u, 0x005831E0u, 0x005831E0u, 0x005831E0u,
        0x00584280u, 0x00584340u, 0x00584470u, 0x005845B0u, 0x00584640u, 0x00584700u, 0x00584750u, 0x005847E0u, 0x00584890u,
    };
    uint32_t eax = entryEax;
    for (int i = 0; i < 19; ++i) {
        const uint8_t on = h2::rd<uint8_t>(list, 0xC);
        eax = (eax & 0xFFFFFF00u) | on;
        if (on == 0) break;
        eax = h2::callThis<uint32_t>(0x00583920, self, kMethods[i]);
    }
    return eax;
}

} // namespace h2::impl
