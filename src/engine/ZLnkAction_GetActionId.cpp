// ZLnkAction::GetActionId -- 0x00472240 -- getter: `mov eax,[ecx+4] ; ret`.
//
//   uint32_t __thiscall ZLnkAction_GetActionId(void* this);      // plain RET, no stack argument (callers 0x0042838E / 0x004283C6 GeomPtrToRef: `mov ecx,[edi+0x14] ; call`); EAX = [this+4] (all of EAX)
//
// Verified in the function lab (tests/lab/ZLnkAction_GetActionId.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZLnkAction_GetActionId(void* self, void* /*edx*/) {
    return h2::rd<uint32_t>(self, 4);
}

} // namespace h2::impl
