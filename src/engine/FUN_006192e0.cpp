// FUN_006192e0 -- 0x006192E0 -- (renderbase.cpp) constructor of a small object holding a Windows handle: store the vtable 0x00663F9C, clear the handle at +5, store a flag byte at +4.
//
//   void* __thiscall FUN_006192e0(void* this, uint8_t flag);     // RET 4; EAX = this
//
//   this[0] = 0x00663F9C (vtable; no virtual call is made here, so no slot number is used) ; [this+5] = 0 (dword, unaligned) ; [this+4] = (uint8_t)flag ; return this ;
// EAX AT THE RET: `mov eax,ecx` is the only write: EAX = this. The flag is the low byte of the stack argument. The same vtable is stored by FUN_00619350 (the destructor body).
// Verified in the function lab (tests/lab/FUN_006192e0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_006192e0(void* self, void* /*edx*/, uint32_t flag) {
    h2::wr<uint32_t>(self, 0, 0x00663F9Cu);
    h2::wr<uint32_t>(self, 0x5, 0u);
    h2::wr<uint8_t>(self, 0x4, static_cast<uint8_t>(flag));
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
