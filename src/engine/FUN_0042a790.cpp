// FUN_0042a790 -- 0x0042A790 -- the characters of a length-prefixed string held by the object: skip a flag byte when bit 0 is set, else return a static empty string.
// Callers: SetLocaleFolder 0x0052F042, FUN_0057BF20 0x0057C1D7, ShowText 0x00495ABC/0x0049686C/0x004A844C, 0x0057C6D1, FUN_0042A9F0 0x0042AA0D (`lea ecx,[esp] ; call`).
//
//   const char* __thiscall FUN_0042a790(void* this);              // plain RET, no stack argument; ECX read first; EAX = a pointer, all of EAX
//
//   p = [this+0];                                                 // pointer to the string record
//   if (*(uint8_t*)p & 1) return p + 1;                           // `inc eax`
//   return 0x006A537C;                                            // `mov eax,0x6a537c`: the ADDRESS of a static empty string (not read here)
//
// Verified in the function lab (tests/lab/FUN_0042a790.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

void* __fastcall FUN_0042a790(void* self, void* /*edx*/) {
    const uint8_t* const p = static_cast<const uint8_t*>(h2::rdp(self, 0));
    if ((h2::rd<uint8_t>(p, 0) & 1u) != 0u) return const_cast<uint8_t*>(p + 1);
    return h2::gaddr(0x006A537C);
}

} // namespace h2::impl
