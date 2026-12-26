// ZActionReloadItem_GetHand -- 0x004857C0 -- getter: the hand pointer/id stored at this+0xC (`mov eax,[ecx+0xC] ; ret`). A vtable method of ZActionReloadItem (data xrefs 0x0064B45C and
// the vtables of the sibling ZLnkAction classes 0x00659358, 0x00661294, 0x00661CB0 ...: identical-code folding merged every `mov eax,[ecx+0xC]` getter into this address).
//
//   uint32_t __thiscall ZActionReloadItem_GetHand(void* this);        // plain RET, no stack argument; EAX = [this+0xC], all of EAX
//
// Reached only through vtables (no direct caller). Verified in the function lab (tests/lab/ZActionReloadItem_GetHand.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZActionReloadItem_GetHand(void* self, void* /*edx*/) {
    return h2::rd<uint32_t>(self, 0xC);
}

} // namespace h2::impl
