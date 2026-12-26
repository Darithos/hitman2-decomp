// HM2CheckInsideMulti_dtor_HM2CheckInsideMulti -- 0x004D5460 -- scalar deleting destructor of HM2CheckInsideMulti (slot 1 of the vtable 0x006532D8 that its constructor body 0x004D5430 stores into
// [this] at 0x004D544A; no direct caller): run the destructor body 0x004D5490 and, when bit 0 of the flag argument is set, call the global handler g_pInt3Handler (0x006A8C88; INT3 when it is
// null). Returns this.
//
//   void* __thiscall HM2CheckInsideMulti_dtor_HM2CheckInsideMulti(void* this, uint32_t flags);   // RET 4; EAX = this (`mov eax,esi` on every path, all of EAX)
//
//   0x004D5490(this);                                  // __thiscall, no stack argument, plain RET (reads ECX first); its result is dead
//   if (flags & 1) { h = [0x006A8C88]; if (h) h(); else INT3; }      // `mov eax,[g] ; test eax,eax ; jz int3 ; call eax` : no argument pushed, the result is dead
//   return this;                                         // execution continues after the INT3 too (the int3 byte falls into `mov eax,esi`)
//
// Same shape and same assumption about the handler as CBar_dtor_CBar (a `void(*)()` that reads no register and no stack argument). The global is read once, only on the flag path.
// Convention from the asm (`mov esi,ecx`, `test byte [esp+8],1`, `ret 4`). PS2 twin: HM2CheckInsideMulti::~HM2CheckInsideMulti.
// Verified in the function lab (tests/lab/HM2CheckInsideMulti_dtor_HM2CheckInsideMulti.cpp). Not hooked into the game.
#include <cstdint>
#include <intrin.h>
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall HM2CheckInsideMulti_dtor_HM2CheckInsideMulti(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x004D5490, self);
    if (flags & 1u) {
        const uint32_t handler = h2::g<uint32_t>(0x006A8C88);
        if (handler != 0u) reinterpret_cast<void(__cdecl*)()>(handler)();
        else __debugbreak();
    }
    return self;
}

} // namespace h2::impl
