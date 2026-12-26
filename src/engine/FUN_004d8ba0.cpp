// FUN_004d8ba0 -- 0x004D8BA0 -- scalar deleting destructor (classinfo.h; listed in vtable data at 0x006539C4, class vtable start not verified from a constructor, no direct caller): run the
// destructor body 0x004D8C50 and, when bit 0 of the flag argument is set, call the global handler g_pInt3Handler (0x006A8C88; INT3 when it is null). Returns this.
//
//   void* __thiscall FUN_004d8ba0(void* this, uint32_t flags);   // RET 4; EAX = this (`mov eax,esi` on every path, all of EAX)
//
//   0x004D8C50(this);                                  // __thiscall, no stack argument, plain RET (RET 0, reads ECX first); its result is dead
//   if (flags & 1) { h = [0x006A8C88]; if (h) h(); else INT3; }      // `mov eax,[g] ; test eax,eax ; jz int3 ; call eax` : no argument pushed, the result is dead
//   return this;                                         // execution continues after the INT3 too (the int3 byte falls into `mov eax,esi`)
//
// Same shape and same assumption about the handler as CBar_dtor_CBar (a `void(*)()` that reads no register and no stack argument). The global is read once, only on the flag path.
// Size 39 includes the INT3 at 0x004D8BC0 (executed on the null-handler path). The vtable slot number is not used by this code.
// Verified in the function lab (tests/lab/FUN_004d8ba0.cpp). Not hooked into the game.
#include <cstdint>
#include <intrin.h>
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_004d8ba0(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x004D8C50, self);
    if (flags & 1u) {
        const uint32_t handler = h2::g<uint32_t>(0x006A8C88);
        if (handler != 0u) reinterpret_cast<void(__cdecl*)()>(handler)();
        else __debugbreak();
    }
    return self;
}

} // namespace h2::impl
