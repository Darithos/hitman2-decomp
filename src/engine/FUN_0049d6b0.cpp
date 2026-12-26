// FUN_0049d6b0 -- 0x0049D6B0 -- vtable method (slot 11 of the event class with vtable 0x0064CDF8): reset the index this->0x7E to -1 when it lies in 0 .. (g_pSysInterface->0x38 >> 10).
//
//   uint32_t __thiscall FUN_0049d6b0(void* this);   // no stack argument, plain RET; EAX = this->0x7E as read at entry (never overwritten)
//
//   v = this->0x7E (signed);  if (v >= 0 && v <= ((int)g_pSysInterface->0x38 >> 10)) this->0x7E = -1;      // `sar edx,10` and `jl` / `jg`: signed
//   return v;                                                                                            // all three exits leave EAX = v
//
// g_pSysInterface (0x006A8C64) is read only when v >= 0, once. The EAX at every `ret` is the loaded v (the store of -1 uses an immediate).
// Verified in the function lab (tests/lab/FUN_0049d6b0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_0049d6b0(void* self, void* /*edx*/) {
    const int32_t v = h2::rd<int32_t>(self, 0x7E);
    if (v >= 0) {
        const int32_t limit = h2::rd<int32_t>(h2::gp(0x006A8C64), 0x38) >> 10;
        if (!(v > limit)) h2::wr<uint32_t>(self, 0x7E, 0xFFFFFFFFu);
    }
    return static_cast<uint32_t>(v);
}

} // namespace h2::impl
