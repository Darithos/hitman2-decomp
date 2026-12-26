// FUN_005528f0 -- 0x005528F0 -- address of the data area of a saveinv.cpp stream object: `lea eax,[ecx+8] ; ret`. Callers (FUN_005556E0 at 0x00555737, FUN_00555620 at 0x005556A8) load ECX
// with the object, call it and use EAX as a pointer.
//
//   void* __thiscall FUN_005528f0(void* this);     // plain RET, no stack argument; EAX = this + 8 (all of EAX)
//
// Verified in the function lab (tests/lab/FUN_005528f0.cpp). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

void* __fastcall FUN_005528f0(void* self, void* /*edx*/) {
    return static_cast<uint8_t*>(self) + 8;
}

} // namespace h2::impl
