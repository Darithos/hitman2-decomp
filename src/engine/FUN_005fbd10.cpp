// FUN_005fbd10 -- 0x005FBD10 -- base-class constructor: vtable 0x0066228C, [this+4] = 0. Returns this.
//
//   void* __thiscall FUN_005fbd10(void* this);            // plain RET, no stack argument (callers 0x005FC1F3 / 0x005FBDD0: ECX = this, nothing pushed)
//
//   [this] = 0x0066228C ;  [this+4] = 0 ;  return this ;   // `mov eax,ecx` first: all of EAX = this
// The callee only uses EAX and leaves ECX / EDX alone (its two callers rely on that: FUN_005fbdd0 keeps ECX, FUN_005fc1f0 keeps `mov edx,ecx`).
// Verified in the function lab (tests/lab/FUN_005fbd10.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

void* __fastcall FUN_005fbd10(void* self, void* /*edx*/) {
    h2::wr<uint32_t>(self, 0, 0x0066228Cu);
    h2::wr<uint32_t>(self, 4, 0u);
    return self;
}

} // namespace h2::impl
