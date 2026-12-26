// FUN_0042a7e0 -- 0x0042A7E0 -- constructor: install the vtable 0x0063F650 and clear the dword at this+4 (caller ZEngineDataBase::ctor 0x0041BFE5: `mov ecx,eax ; call`; the caller keeps EAX).
//
//   void* __thiscall FUN_0042a7e0(void* this);                    // plain RET, no stack argument; EAX = this (`mov eax,ecx`), all of EAX
//
//   [this+0] = 0x0063F650;  [this+4] = 0;  return this;
//
// Verified in the function lab (tests/lab/FUN_0042a7e0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

void* __fastcall FUN_0042a7e0(void* self, void* /*edx*/) {
    h2::wr<uint32_t>(self, 0, 0x0063F650u);
    h2::wr<uint32_t>(self, 4, 0u);
    return self;
}

} // namespace h2::impl
