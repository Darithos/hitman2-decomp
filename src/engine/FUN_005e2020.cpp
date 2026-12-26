// FUN_005e2020 -- 0x005E2020 -- address of the embedded member at this+0x24. `lea eax,[ecx+0x24] ; ret`.
//
//   void* __thiscall FUN_005e2020(void* this);        // plain RET, no stack argument; EAX = this + 0x24 (all of EAX); no direct caller and no data reference found
//
// Verified in the function lab (tests/lab/FUN_005e2020.cpp). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

void* __fastcall FUN_005e2020(void* self, void* /*edx*/) {
    return static_cast<uint8_t*>(self) + 0x24;
}

} // namespace h2::impl
