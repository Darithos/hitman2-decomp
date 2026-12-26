// ZPlayer vtable slot 341 -- 0x0045C170 -- decrement the counter at +0xB22; when it reaches exactly zero set the byte flag at +0xB0F to 1.
//
//   uint32_t __thiscall ZPlayer_vf341(ZPlayer* this /*ECX*/, uint32_t entryEax /*EDX; the hook stub passes the caller's EAX there*/);   // RET; EAX = the caller's EAX unchanged
//
// EAX AT THE RET: the original never writes EAX (DEC dword [ECX+0xB22] ; JNZ ; MOV byte [ECX+0xB0F],1 ; RET touch memory and flags only), so on EVERY path the caller
// gets back its own EAX. It was `void` until 2026-10-11 (audit: eax=leftover); a hooked void version handed callers that read EAX whatever the compiler left there.
// Verified in the function lab (tests/lab/ZPlayer_vf341.cpp, called through an EaxThunk with a random entry EAX, full EAX compared).
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZPlayer_vf341(void* self, uint32_t entryEax) {
    const uint32_t counter = rd<uint32_t>(self, 0xB22) - 1;
    wr<uint32_t>(self, 0xB22, counter);
    if (counter == 0) wr<uint8_t>(self, 0xB0F, 1);
    return entryEax;                                  // neither path writes EAX
}

} // namespace h2::impl
