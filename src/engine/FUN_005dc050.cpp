// FUN_005dc050 -- 0x005DC050 -- constructor of the script value cell (8 bytes: payload dword at +0, type tag byte at +4): payload 0, tag 0 ("empty"); returns this.
//
//   uint32_t __thiscall FUN_005dc050(void* this);                   // plain RET, no stack argument; callers 0x005DAD7D, 0x005DAF3D, 0x005DB421 (`lea ecx,[esp+..] ; call`)
//
//   [this] = 0 ; (byte)[this+4] = 0 ; return this ;                // `mov eax,ecx` first: EAX = this at the ret
//
// Verified in the function lab (tests/lab/FUN_005dc050.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005dc050(void* self, void* /*edx*/) {
    h2::wr<uint32_t>(self, 0, 0u);
    h2::wr<uint8_t>(self, 4, 0u);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
