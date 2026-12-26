// FUN_0041b310 -- 0x0041B310 -- vtable slot 0 (0x0063C158) of the locked heap-wrapper class: scalar deleting destructor.
//
//   void* __thiscall FUN_0041b310(void* this, uint32_t flags);         // RET 4; EAX = this (`mov eax,esi`)
//
//   0x0041B330(this);                                   // the destructor body, __thiscall, no stack argument, plain RET (reads ECX)
//   if (flags & 1) 0x004029D0(this);                    // operator delete: __cdecl (caller does `add esp,4`), reads no ECX (loads it from the global first)
//   return this;
// Convention: vtable slot 0 (ECX = this, RET 4 for the flag). The destructor body 0x0041B330 sets up an SEH frame and calls the DeleteCriticalSection import, which is why it is
// mocked in the lab.
// Verified in the function lab (tests/lab/FUN_0041b310.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall FUN_0041b310(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<void>(0x0041B330, self);
    if (flags & 1u) h2::callCdecl<void>(0x004029D0, self);
    return self;
}

} // namespace h2::impl
