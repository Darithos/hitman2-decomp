// FUN_005f4f20 -- 0x005F4F20 -- getter: return the dword at this+0xA274 (the object pointer FUN_005f43c0 queries).
//
//   uint32_t __thiscall FUN_005f4f20(void* this);                   // plain RET, no stack argument; EAX = [this+0xA274] (`mov eax,[ecx+0xa274]`: all of EAX)
//
// No direct caller: referenced only from the vtable cell 0x00661F14 (vtable slot, thiscall by convention: ECX is read before it is written).
// Verified in the function lab (tests/lab/FUN_005f4f20.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005f4f20(void* self, void* /*edx*/) {
    return h2::rd<uint32_t>(self, 0xA274);
}

} // namespace h2::impl
