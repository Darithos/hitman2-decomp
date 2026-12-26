// FUN_005df520 -- 0x005DF520 -- constructor-like stub: store the vtable 0x00661210 into this and remember this in the global 0x006C6EA4; returns this.
//
//   void* __thiscall FUN_005df520(void* this);                      // plain RET, no stack argument; EAX = this (`mov eax,ecx`, all of EAX)
//
//   [this] = 0x00661210;  g[0x006C6EA4] = this;  return this;
// Verified in the function lab (tests/lab/FUN_005df520.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"

namespace h2::impl {

using h2::wr;

void* __fastcall FUN_005df520(void* self, void* /*edx*/) {
    wr<uint32_t>(self, 0, 0x00661210u);
    h2::gset<uint32_t>(0x006C6EA4, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)));
    return self;
}

} // namespace h2::impl
