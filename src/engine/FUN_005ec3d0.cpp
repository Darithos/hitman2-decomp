// FUN_005ec3d0 -- 0x005EC3D0 -- getter: return the dword at this+0x4A00 (a pointer-sized field; FUN_005f0cb0 reads the same field).
//
//   uint32_t __thiscall FUN_005ec3d0(void* this);                   // plain RET, no stack argument; vtable data references only (0x006614E4, 0x006618D4)
//
//   mov eax,[ecx+0x4A00] ; ret                                       -- EAX = the whole dword
// EAX AT THE RET: written in full by `mov eax,[mem]`, so no entryEax. No direct caller (vtable slots only): the convention is decided from the asm (ECX read, plain RET).
// Verified in the function lab (tests/lab/FUN_005ec3d0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005ec3d0(void* self, void* /*edx*/) {
    return h2::rd<uint32_t>(self, 0x4A00);
}

} // namespace h2::impl
