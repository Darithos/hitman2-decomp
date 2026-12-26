// ZTreeGroup_vf201 -- 0x00457430 -- returns the dword table entry [this + 0x5D + index*4] (index = the stack argument, used as a full 32-bit register: the address arithmetic wraps).
//
//   uint32_t __thiscall ZTreeGroup_vf201(void* this, uint32_t index);   // RET 4
//
// EAX at the RET: the whole EAX is written (`mov eax,[ecx+eax*4+0x5D]`): the loaded dword.
// Verified in the function lab (tests/lab/ZTreeGroup_vf201.cpp). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZTreeGroup_vf201(void* self, void* /*edx*/, uint32_t index) {
    // ecx + index*4 + 0x5D, evaluated in 32 bits like the original
    const uintptr_t a = reinterpret_cast<uintptr_t>(self) + static_cast<uintptr_t>(index * 4u + 0x5Du);
    return rd<uint32_t>(reinterpret_cast<const void*>(a), 0);
}

} // namespace h2::impl
