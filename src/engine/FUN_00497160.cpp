// FUN_00497160 -- 0x00497160 -- vtable method: if the 16-bit key argument equals the word at this+0x72, copy the byte at this+0x74 to the output byte; always return 0.
//
//   uint32_t __thiscall FUN_00497160(void* this, uint32_t key, uint8_t* out);   // RET 8; EAX = 0 (full: `xor eax,eax`)
//
//   if ((uint16_t)key == *(uint16_t*)(this+0x72))  *out = *(uint8_t*)(this+0x74);
//   return 0;
//
// The key is a `short` pushed as a dword: only its low 16 bits (`mov ax,[esp+4]`) are compared. Referenced only from a vtable (data xref 0x0064C734): no direct caller; the convention is
// the asm's (ECX read as `this`, two stack arguments popped by RET 8). `xor eax,eax` writes ALL of EAX: uint32_t, not bool.
// Verified in the function lab (tests/lab/FUN_00497160.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00497160(void* self, void* /*edx*/, uint32_t key, void* out) {
    if (static_cast<uint16_t>(key) == h2::rd<uint16_t>(self, 0x72)) {
        h2::wr<uint8_t>(out, 0, h2::rd<uint8_t>(self, 0x74));
    }
    return 0u;
}

} // namespace h2::impl
