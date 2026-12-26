// FUN_00428050 -- 0x00428050 -- geombuffer.cpp: obtain a zeroed buffer of `size` bytes rounded up to 16: use the caller's `buf`, or allocate one from the geometry buffer when `buf` is null.
//
//   uint32_t __thiscall FUN_00428050(void* this, uint32_t size, uint32_t buf);   // RET 8; ECX read (`mov edi,ecx`); EAX = `buf` (the original argument) when size == 0, else the zeroed buffer (full EAX)
//
//   if (size == 0) return buf;
//   n = (size + 0xF) & ~0xF ;
//   if (buf == 0) {
//       off = 0x004285F0([this+0x18], n, 1) ;                                         // __thiscall, RET 8 (allocate n bytes)
//       a = [0x006A8C58] ; vt = [a] ;                                                  // global object pointer, read BEFORE the next call ...
//       p = 0x004285D0([this+0x18], off) ;                                             // __thiscall, RET 4: [ecx+4] + off
//       vf18 on [0x006A8C58] (RE-READ; the vtable of the first read: `call [ebp+0x48]`) (p, n, 0xAF0000) ;   // slot 18, 3 arguments (the `push 0xAF0000 ; push n` were pushed earlier and stay for this call)
//       buf = 0x004285D0([this+0x18], off) ;
//   }
//   memset(buf, 0, n) ;  [buf+8] = 0 ;  return buf ;                                  // `rep stosd` (n>>2 dwords) then `rep stosb` (n&3 bytes), written as loops
//
// Global 0x006A8C58 is read twice (vtable source first, receiver second, as the original: `mov eax,[g] ; mov ebp,[eax]` ... `mov ecx,[g]`). receiver unknown slot 18 (wide-list mixed-pop set
// [0,1,2,3,4,5,7]; the three pushed arguments are all popped by it). The original does not touch EBX/EBP beyond push/pop.
// Verified in the function lab (tests/lab/FUN_00428050.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_00428050(void* self, void* /*edx*/, uint32_t size, uint32_t buf) {
    if (size == 0u) return buf;
    const uint32_t n = (size + 0xFu) & 0xFFFFFFF0u;
    if (buf == 0u) {
        const uint32_t off = h2::callThis<uint32_t>(0x004285F0, h2::rdp(self, 0x18), n, 1u);
        void* const a1 = h2::gp(0x006A8C58);
        const uint32_t p = h2::callThis<uint32_t>(0x004285D0, h2::rdp(self, 0x18), off);
        void* const a2 = h2::gp(0x006A8C58);
        h2::vcallOn<uint32_t>(a1, 18, a2, p, n, 0x00AF0000u);
        buf = h2::callThis<uint32_t>(0x004285D0, h2::rdp(self, 0x18), off);
    }
    uint32_t* d = reinterpret_cast<uint32_t*>(static_cast<uintptr_t>(buf));
    for (uint32_t k = n >> 2; k != 0; --k) { *d = 0u; ++d; }
    uint8_t* b = reinterpret_cast<uint8_t*>(d);
    for (uint32_t k = n & 3u; k != 0; --k) { *b = 0; ++b; }
    h2::wr<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(buf)), 8, 0u);
    return buf;
}

} // namespace h2::impl
