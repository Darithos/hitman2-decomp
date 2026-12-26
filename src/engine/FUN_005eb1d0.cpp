// FUN_005eb1d0 -- 0x005EB1D0 -- getter: return the dword at this+0x4B70 (the element count of a table at this+0x4B64 .. used by FUN_005eb1e0 / FUN_005eb2a0).
//
//   uint32_t __thiscall FUN_005eb1d0(void* this);                   // plain RET, no stack argument; vtable data reference only (0x00661638, slot 142 of the class at 0x00661400)
//
//   mov eax,[ecx+0x4B70] ; ret                                       -- EAX = the whole dword
// EAX AT THE RET: written in full by `mov eax,[mem]`, so no entryEax. No direct caller exists (vtable slot only): the convention is decided from the asm (ECX read, plain RET).
// Verified in the function lab (tests/lab/FUN_005eb1d0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005eb1d0(void* self, void* /*edx*/) {
    return h2::rd<uint32_t>(self, 0x4B70);
}

} // namespace h2::impl
