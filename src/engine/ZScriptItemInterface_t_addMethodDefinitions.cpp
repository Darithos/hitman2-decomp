// ZScriptItemInterface_t::addMethodDefinitions(OpaqueMethodList_t&) -- 0x0057DDF0 (item_if.cpp) -- registers the 21 script call methods of the item
// interface (CreateItem, DestroyItem, GetRef, ... PlayItemSound, names from the PS2 twin) with registerCallMethod 0x0057DDB0, one after the other,
// as long as the byte list->0x0C is non-zero (it is re-read before every call; the list is the stack argument).
//
//   uint32_t __thiscall ZScriptItemInterface_t_addMethodDefinitions(ZScriptItemInterface_t* this, OpaqueMethodList_t* list);   // RET 4
//
// EAX at return (R1): the original loads the flag with `mov al,[esi+0xc]` before each test, so on an exit through `je` EAX is the PREVIOUS EAX with
// AL = 0: the caller's EAX (entryEax) when the very first test fails, else the last registerCallMethod result with AL = 0. After the 21st call EAX is
// that call's result. registerCallMethod (0x0057DDB0) writes all of EAX on every path (it starts with `mov eax,[0x006B5D48]`), so no preload thunk.
// registerCallMethod is __thiscall-shaped (RET 4, reads ECX only on its overflow path), called with ECX = this.
// Verified in the function lab (tests/lab/ZScriptItemInterface_t_addMethodDefinitions.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZScriptItemInterface_t_addMethodDefinitions(void* self, uint32_t entryEax, void* list) {
    static const uint32_t kMethods[21] = {
        0x0057E1A0u, 0x0057E450u, 0x0057E570u, 0x0057E7C0u, 0x0057E8A0u, 0x0057EA50u, 0x0057EC60u,
        0x0057ED70u, 0x0057F2C0u, 0x0057F5E0u, 0x0057F450u, 0x0057F7A0u, 0x0057F900u, 0x0057FC00u,
        0x0057FE80u, 0x0057F0C0u, 0x0057F1C0u, 0x0057E000u, 0x0057E090u, 0x0057FF30u, 0x0057FFD0u,
    };
    uint32_t eax = entryEax;
    for (int i = 0; i < 21; ++i) {
        const uint8_t enabled = h2::rd<uint8_t>(list, 0x0C);
        eax = (eax & 0xFFFFFF00u) | enabled;
        if (enabled == 0) return eax;
        eax = h2::callThis<uint32_t>(0x0057DDB0, self, kMethods[i]);   // registerCallMethod(fn)
    }
    return eax;
}

} // namespace h2::impl
