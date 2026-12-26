// ZScriptDialogInterface_t_addMethodDefinitions -- 0x0057A560 -- dialog_if.cpp: register the dialog script interface's 19 call methods one after the other, stopping as soon as
// the byte [list+0xC] is zero (it is re-read before every registration; registerCallMethod may clear it on its overflow path).
//
//   uint32_t __thiscall ZScriptDialogInterface_t::addMethodDefinitions(OpaqueMethodList_t& list);   // RET 4; ECX = this, handed to every call (`mov edi,ecx` / `mov ecx,edi`)
//
//   for (each of the 19 method addresses m, in the original's order) { if (!list[0xC]) break; registerCallMethod(m); }
//   registerCallMethod 0x0057A520: one stack argument, RET 4; it reads ECX (this) on its overflow path, so it is called as __thiscall. Its first instruction is
//   `mov eax,[0x006B5BA0]`: it writes all of EAX on every path (no callee-EAX case).
//
// EAX AT THE RET: this function writes only AL (`mov al,[esi+0xC]`). On an early exit AL = 0 and bits 8..31 are the caller's EAX (no call made: `entryEax`, the second
// parameter) or the last registerCallMethod result; after all 19 calls EAX is the last call's result in full. Tracked in a local and returned in full.
// Written as C++ (loop over the original's method addresses; the pushed values are code addresses, checked against decomp\lab\0057A560.asm). No global touched directly.
// Size 420; no padding inside. Sibling set 0057A560 (FIRST): ZScriptEngineInterface_t_addMethodDefinitions 0x0057CF40, ZScriptSoundInterface_t_addMethodDefinitions 0x00583960.
// Verified in the function lab (tests/lab/ZScriptDialogInterface_t_addMethodDefinitions.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZScriptDialogInterface_t_addMethodDefinitions(void* self, uint32_t entryEax, void* list) {
    static const uint32_t kMethods[19] = {
        0x0057A7F0u, 0x0057A740u, 0x0057A790u, 0x0057A880u, 0x0057A8D0u, 0x0057A920u, 0x0057ACB0u, 0x0057B600u, 0x0057B1C0u, 0x0057B6D0u,
        0x0057B710u, 0x0057BB90u, 0x0057B7F0u, 0x0057C920u, 0x0057C700u, 0x0057C930u, 0x0057BD10u, 0x0057C510u, 0x0057CA20u,
    };
    uint32_t eax = entryEax;
    for (int i = 0; i < 19; ++i) {
        const uint8_t on = h2::rd<uint8_t>(list, 0xC);
        eax = (eax & 0xFFFFFF00u) | on;
        if (on == 0) break;
        eax = h2::callThis<uint32_t>(0x0057A520, self, kMethods[i]);
    }
    return eax;
}

} // namespace h2::impl
