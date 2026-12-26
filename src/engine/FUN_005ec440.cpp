// FUN_005ec440 -- 0x005EC440 -- getter: return the dword at this+0x4B8C.
//
//   uint32_t __thiscall FUN_005ec440(void* this);                   // plain RET, no stack argument; vtable data reference only (0x0066164C)
//
//   mov eax,[ecx+0x4B8C] ; ret                                       -- EAX = the whole dword
// EAX AT THE RET: written in full by `mov eax,[mem]`, so no entryEax. No direct caller (vtable slot only): the convention is decided from the asm (ECX read, plain RET).
// Verified in the function lab (tests/lab/FUN_005ec440.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005ec440(void* self, void* /*edx*/) {
    return h2::rd<uint32_t>(self, 0x4B8C);
}

} // namespace h2::impl
