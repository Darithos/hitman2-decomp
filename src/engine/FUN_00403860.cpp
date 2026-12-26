// FUN_00403860 -- 0x00403860 -- address of the sub-object at this+0xAC: `lea eax,[ecx+0xac] ; ret`.
//
//   void* __thiscall FUN_00403860(void* this);                      // plain RET, no stack argument; EAX = this + 0xAC (all of EAX)
//
// Verified in the function lab (tests/lab/FUN_00403860.cpp). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

void* __fastcall FUN_00403860(void* self, void* /*edx*/) {
    return static_cast<uint8_t*>(self) + 0xAC;
}

} // namespace h2::impl
