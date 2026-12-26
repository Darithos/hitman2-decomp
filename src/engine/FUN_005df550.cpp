// FUN_005df550 -- 0x005DF550 -- destructor body of ScriptHostInterface_t (hostinterface.cpp): store the class vtable and clear the global 0x006C6EA4 (the "current host interface" pointer).
//
//   uint32_t __thiscall FUN_005df550(void* this);                    // plain RET, no stack argument; EAX = the CALLER's EAX (never written)
//
//   [this+0] = 0x00661210 ;          // the class vtable (the address the original STORES into [this]; no virtual call here, so no slot numbers)
//   [0x006C6EA4] = 0 ;
//   return entry EAX ;
//
// EAX AT THE RET: no instruction writes EAX, so the original returns the caller's EAX unchanged: `entryEax` (the hook stub copies the caller's EAX into EDX for such functions).
// Callers: ~ScriptHostInterface_t (0x005DF530, via `call`, result ignored), the SEH unwind funclets at 0x00639243 / 0x00639266, 0x005E35E3.
// Verified in the function lab (tests/lab/FUN_005df550.cpp; EaxThunk). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005df550(void* self, uint32_t entryEax) {
    h2::wr<uint32_t>(self, 0, 0x00661210u);
    h2::gset<uint32_t>(0x006C6EA4, 0u);
    return entryEax;
}

} // namespace h2::impl
