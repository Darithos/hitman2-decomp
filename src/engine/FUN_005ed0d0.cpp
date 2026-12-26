// FUN_005ed0d0 -- 0x005ED0D0 -- slot 0 of the class with vtable 0x006617F8: copy `size` bytes from the buffer pointed to by this+0x230C to `dest`.
//
//   uint32_t __thiscall FUN_005ed0d0(void* this, void* dest, uint32_t size);    // RET 8; EAX = size (`mov eax,[esp+8]` is the first instruction and nothing writes EAX again)
//
//   src = [this+0x230C];
//   rep movsd (size >> 2 dwords)  then  rep movsb (size & 3 bytes)            // forward copy, direction flag clear; dest/src are copied as given (an overlap behaves like the string instructions)
//   return size;
// Implemented with the __movsd / __movsb intrinsics (the same rep movs instructions). ESI/EDI are callee-saved in the original (push/pop) and stay so here.
// Callers: vtable slot only (0x006617F8). Convention from the asm (ECX = this, two stack arguments, `RET 8`).
// Verified in the function lab (tests/lab/FUN_005ed0d0.cpp). Not hooked into the game.
#include <intrin.h>
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005ed0d0(void* self, void* /*edx*/, void* dest, uint32_t size) {
    const uint8_t* src = static_cast<const uint8_t*>(h2::rdp(self, 0x230C));
    uint8_t* dst = static_cast<uint8_t*>(dest);
    const uint32_t words = size >> 2;
    __movsd(reinterpret_cast<unsigned long*>(dst), reinterpret_cast<const unsigned long*>(src), words);
    __movsb(dst + words * 4u, src + words * 4u, size & 3u);
    return size;
}

} // namespace h2::impl
