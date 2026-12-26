// CClothBundle_GetHitmanAs -- 0x004CC730 -- getter: return the dword at this+0x74 (the "hitman as" id that CClothBundle::Save writes and LoadInit stores at +0x74).
//
//   uint32_t __thiscall CClothBundle_GetHitmanAs(void* this);       // plain RET, no stack argument; EAX = [this+0x74] (`mov eax,[ecx+0x74]`, all of EAX)
//
// Class CClothBundle (vtable 0x00652BE8, stored by its constructor at 0x004CC6FD). Convention from the asm only (ECX read, plain RET, no stack read); no direct caller was checked.
// PS2 twin: CClothBundle::GetHitmanAs() const reads +0x78 (the PS2 layout differs by 4).
// Verified in the function lab (tests/lab/CClothBundle_GetHitmanAs.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall CClothBundle_GetHitmanAs(void* self, void* /*edx*/) {
    return h2::rd<uint32_t>(self, 0x74);
}

} // namespace h2::impl
