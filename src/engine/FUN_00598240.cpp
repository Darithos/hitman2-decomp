// FUN_00598240 -- 0x00598240 -- CMoveAlongPath getter: store a 12-byte vector (this[0], this[0x4D], this[8]) into the caller's buffer.
//
//   uint32_t __thiscall FUN_00598240(void* this, void* out);   // RET 4; EAX = out (the argument pointer)
//
//   mov edx,[ecx] ; mov eax,[esp+4] ; mov [eax],edx ; mov edx,[ecx+0x4D] ; mov [eax+4],edx ; mov ecx,[ecx+8] ; mov [eax+8],ecx ; ret 4
//
// Access order kept (read, write, read, write, read, write): out may overlap this.
// Verified in the function lab (tests/lab/FUN_00598240.cpp, including overlapping buffers). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00598240(void* self, void* /*edx*/, void* out) {
    h2::wr<uint32_t>(out, 0, h2::rd<uint32_t>(self, 0));
    h2::wr<uint32_t>(out, 4, h2::rd<uint32_t>(self, 0x4d));
    h2::wr<uint32_t>(out, 8, h2::rd<uint32_t>(self, 8));
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(out));
}

} // namespace h2::impl
