// FUN_005e4d90 -- 0x005E4D90 -- destroy the SDL singleton: when the global instance pointer 0x006C7044 is non-null, run its cleanup (0x005E4B80), free it and clear the global.
//
//   uint32_t __thiscall FUN_005e4d90(void* this /*unused*/);        // plain RET, no stack argument (caller FUN_005DC380 0x005DC3B6: `call` with nothing pushed); ECX never read before it is written
//
//   p = [0x006C7044];
//   if (p == 0) return;                                  // no EAX write on this path: EAX = the CALLER's EAX -> `entryEax` (the hook stub passes it in EDX)
//   0x005E4B80(p);                                       // __thiscall, no stack argument, plain RET; result dead
//   r = 0x005F4400(p);                                   // __cdecl `push esi ; call ; add esp,4`; EAX = r (it writes EAX as its first instruction)
//   [0x006C7044] = 0;                                    // the global is cleared AFTER the free
//   return r;
// Globals: 0x006C7044 (read, written). Verified in the function lab (tests/lab/FUN_005e4d90.cpp; EaxThunk). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005e4d90(void* /*ecx*/, uint32_t entryEax) {
    void* const p = h2::gp(0x006C7044);
    if (p == nullptr) return entryEax;
    h2::callThis<uint32_t>(0x005E4B80, p);
    const uint32_t r = h2::callCdecl<uint32_t>(0x005F4400, p);
    h2::gset<uint32_t>(0x006C7044, 0u);
    return r;
}

} // namespace h2::impl
