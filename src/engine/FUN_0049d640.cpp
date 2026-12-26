// FUN_0049d640 -- 0x0049D640 -- copy the NUL-terminated string a1 into this+0x82 (terminator included), clamp the signed dword this+0x7E to >= 0, then call virtual slot 11 (+0x2C) on this. Returns 0.
// Vtable-only (data reference 0x0064CE7C, no direct caller); ECX = this (read first).
//
//   uint32_t __thiscall FUN_0049d640(void* this, const char* a1);   // RET 4; EAX = 0 (`xor eax,eax` before the ret, all of EAX)
//
//   do { b = *src; *dst++ = b; ++src; } while (b != 0);   // byte loop, dst = this+0x82 (`mov dl,[eax] ; mov [esi+eax],dl ; inc eax ; test dl,dl ; jnz`): no bound, an overlapping src/dst behaves as the byte loop does
//   if ((int32_t)[this+0x7E] < 0) [this+0x7E] = 0;        // `test eax,eax ; jge` (signed)
//   this->vtable[0x2C/4 = 11]();                          // `mov eax,[ecx] ; call [eax+0x2c]`: __thiscall, no stack argument; result dead; vtable pointer read AFTER the copy and the clamp
//   return 0;
//
// The `lea ecx,[ecx]` inside the original is alignment padding in front of the loop (executed as a 3-byte no-op), nothing to reproduce.
// Verified in the function lab (tests/lab/FUN_0049d640.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0049d640(void* self, void* /*edx*/, const char* a1) {
    const volatile uint8_t* s = reinterpret_cast<const volatile uint8_t*>(a1);
    volatile uint8_t* d = static_cast<volatile uint8_t*>(self) + 0x82;
    uint8_t b;
    do {
        b = *s;
        *d = b;
        ++s;
        ++d;
    } while (b != 0);
    if (static_cast<int32_t>(h2::rd<uint32_t>(self, 0x7E)) < 0) h2::wr<uint32_t>(self, 0x7E, 0u);
    h2::vcall<uint32_t>(self, 11);
    return 0u;
}

} // namespace h2::impl
