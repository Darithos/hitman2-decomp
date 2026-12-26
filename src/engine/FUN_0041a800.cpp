// FUN_0041a800 -- 0x0041A800 -- increment the dword at this+0x49 (an unaligned field).
//
//   uint32_t __thiscall FUN_0041a800(void* this);   // plain RET, no stack arguments; EAX is NEVER written: the CALLER's EAX on entry comes back
//
// `inc dword ptr [ecx+0x49] ; ret`. Convention: __thiscall (ECX read; held in the vtable data at 0x0063C0D0 / 0x0063C1B0).
// EAX AT THE RET: never written -> `entryEax` (the hook stub copies the caller's EAX into EDX for functions whose second parameter is so named).
// Verified in the function lab (tests/lab/FUN_0041a800.cpp) with random entry EAX through lab::EaxThunk. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_0041a800(void* self, uint32_t entryEax) {
    h2::wr<uint32_t>(self, 0x49, h2::rd<uint32_t>(self, 0x49) + 1u);
    return entryEax;
}

} // namespace h2::impl
