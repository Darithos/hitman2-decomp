// CCutSequence_Command -- 0x0048FF20 -- command lookup of the CCutSequence class (referenced only from the vtable slot at 0x0064C044): when the low word of the first argument equals the
// word at this+0x7B, store the address this+0x72 through the pointer in the second argument. Always returns 0.
//
//   uint32_t __thiscall CCutSequence_Command(void* this, uint32_t id, uint32_t* out);   // RET 8; EAX = 0 (`xor eax,eax`, all of EAX)
//
//   if ((uint16_t)id == *(uint16_t*)(this + 0x7B)) *out = this + 0x72;     // `mov ax,[esp+4] ; cmp ax,[ecx+0x7b]`: a 16-bit compare of the argument's low word; `add ecx,0x72 ; mov [edx],ecx`
//   return 0;
//
// Verified in the function lab (tests/lab/CCutSequence_Command.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall CCutSequence_Command(void* self, void* /*edx*/, uint32_t id, void* out) {
    if (static_cast<uint16_t>(id) == h2::rd<uint16_t>(self, 0x7B))
        h2::wr<uint32_t>(out, 0, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)) + 0x72u);
    return 0u;
}

} // namespace h2::impl
