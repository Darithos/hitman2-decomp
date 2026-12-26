// FUN_005b74b0 -- 0x005B74B0 (18 bytes) -- vtable slot 5 of the iozip table 0x0065F4B8 (the dword 0x0065F4CC): call the method 0x005B7580 (a path lookup:
// it copies the name with '/' turned into '\\' and searches) and turn its result into a flag.
//
//   uint32_t __thiscall FUN_005b74b0(void* this, const char* name);        // RET 4 (one stack argument); ECX = this, handed on unchanged to 0x005B7580
//
//   mov eax,[esp+4] ; push eax ; call 0x005B7580 ; test eax,eax ; setne al ; ret 4
//
// EAX = (r & 0xFFFFFF00) | (r != 0) with r = 0x005B7580(this, name): `setne al` writes AL only, bits 8..31 are the callee's (r's) bits. 0x005B7580 is
// __thiscall with one stack argument (RET 4; `mov ebx,ecx` at +0x0F, ECX not written before) and writes all of EAX (`xor eax,eax` at +0x15 on every
// path), so its EAX is fully defined and no preload is needed. Convention of this function: ECX is not read here but is the live receiver of the callee
// (handed on), RET 4: __thiscall. Referenced by the table slot only (no direct caller in the census). No globals, no x87.
// Verified in the function lab (tests/lab/FUN_005b74b0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005b74b0(void* self, void* /*edx*/, uint32_t name) {
    const uint32_t r = h2::callThis<uint32_t>(0x005B7580, self, name);
    return (r & 0xFFFFFF00u) | (r != 0 ? 1u : 0u);
}

} // namespace h2::impl
