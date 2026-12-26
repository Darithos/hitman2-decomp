// ZLINEOBJ vtable slot 127 -- 0x004C06C0 -- scalar-deleting destructor: run the destructor body 0x004C06E0 and, when bit 0 of the flag argument is set, free the object.
//
//   ZLINEOBJ* __thiscall ZLINEOBJ_vf127(ZLINEOBJ* this, uint32_t flags);       // RET 4; EAX = this (the original returns ESI)
//
// callThis(0x004C06E0, this);                           // the destructor body (installs the base vtable, frees the buffer at +0x128, runs ~ZCHAROBJ), __thiscall, no stack args, RET 0
// if (flags & 1) callCdecl(0x0043EE40, this);           // `push esi ; call ; add esp,4`: a cdecl free-style routine with one stack argument
// return this;
// The result of the two calls is not used (EAX is rewritten by `mov eax,esi`). Verified in the function lab (tests/lab/ZLINEOBJ_vf127.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLINEOBJ_vf127(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x004C06E0, self);
    if ((flags & 1u) != 0u) h2::callCdecl<uint32_t>(0x0043EE40, self);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
