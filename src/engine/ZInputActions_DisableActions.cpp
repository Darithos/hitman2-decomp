// ZInputActions::DisableActions -- 0x00409560 (ZInputActions vtable 0x0063B758, slot 25 at 0x0063B7BC) -- one more "actions disabled" request: ++this->disableCount.
//
//   uint32_t __thiscall ZInputActions_DisableActions(ZInputActions* this);    // plain RET, no stack argument; EAX = the CALLER'S EAX on entry (never written)
//
//   inc dword ptr [ecx+0x1214] ; ret                                           ; the counter is tested by CheckAction (0x00409430: any non-zero value blocks every action)
//
// EAX: the original never touches it, so it returns the caller's EAX unchanged: `entryEax` (the hook stub copies the caller's EAX into EDX for a second parameter of that name).
// The flags set by the INC are not an output. Decided from the asm: thiscall, no stack arguments (the vtable is the only reference).
// Verified in the function lab (tests/lab/ZInputActions_DisableActions.cpp), full EAX and the counter compared; original entered through lab::EaxThunk. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;

uint32_t __fastcall ZInputActions_DisableActions(void* self, uint32_t entryEax) {
    wr<uint32_t>(self, 0x1214, rd<uint32_t>(self, 0x1214) + 1u);
    return entryEax;
}

} // namespace h2::impl
