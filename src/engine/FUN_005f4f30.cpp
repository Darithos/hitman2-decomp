// FUN_005f4f30 -- 0x005F4F30 -- reset a sound object (sound.cpp): run the 0x005AE590 initialiser on the sub-object at this+0x19, zero eleven fields, store the vtable 0x00661FD0, return this.
//
//   uint32_t __thiscall FUN_005f4f30(void* this);     // plain RET, no stack argument; EAX = this (`mov eax,esi`)
//
//   0x005AE590(this + 0x19);                          // __thiscall, plain RET (returns its ECX, the result is not used: EAX is overwritten by `xor eax,eax`)
//   [this+0x11F9] = [this+0x11FD] = [this+0x1201] = [this+0x1205] = 0;
//   [this+0x11E9] = [this+0x11ED] = [this+0x11F1] = [this+0x11F5] = 0;
//   [this+0xC5] = [this+4] = [this+8] = 0;            // dwords
//   byte [this+0x1209] = 0;
//   [this] = 0x00661FD0;                              // vtable address stored by the original (same one the SEH constructor 0x005F4FB0 stores)
//   return this;
//
// No callers by direct call (vtable / constructor use). Verified in the function lab (tests/lab/FUN_005f4f30.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005f4f30(void* self, void* /*edx*/) {
    h2::callThis<uint32_t>(0x005AE590, reinterpret_cast<uint8_t*>(self) + 0x19);
    h2::wr<uint32_t>(self, 0x11F9, 0u);
    h2::wr<uint32_t>(self, 0x11FD, 0u);
    h2::wr<uint32_t>(self, 0x1201, 0u);
    h2::wr<uint32_t>(self, 0x1205, 0u);
    h2::wr<uint32_t>(self, 0x11E9, 0u);
    h2::wr<uint32_t>(self, 0x11ED, 0u);
    h2::wr<uint32_t>(self, 0x11F1, 0u);
    h2::wr<uint32_t>(self, 0x11F5, 0u);
    h2::wr<uint32_t>(self, 0xC5, 0u);
    h2::wr<uint32_t>(self, 0x4, 0u);
    h2::wr<uint32_t>(self, 0x8, 0u);
    h2::wr<uint8_t>(self, 0x1209, 0);
    h2::wr<uint32_t>(self, 0x0, 0x00661FD0u);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
