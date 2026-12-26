// FUN_005eaed0 -- 0x005EAED0 -- SDL engine vtable slot (data reference 0x0066158C): return the ADDRESS of the global 0x006CB068 (`mov eax,0x6CB068 ; ret`).
//
//   void* __thiscall FUN_005eaed0(void* this);           // plain RET, no stack argument, ECX unused; vtable data reference only (no direct caller)
//
// EAX at the RET = 0x006CB068 in full (the address, not a read of the global: nothing to declare). Verified in the function lab (tests/lab/FUN_005eaed0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

void* __fastcall FUN_005eaed0(void* /*self*/, void* /*edx*/) {
    return h2::gaddr(0x006CB068);
}

} // namespace h2::impl
