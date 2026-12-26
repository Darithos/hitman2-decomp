// FUN_004070e0 -- 0x004070E0 -- a virtual getter that returns the global dword 0x006832F4: `mov eax,[0x006832F4] ; ret`.
//
//   uint32_t __thiscall FUN_004070e0(void* this);                   // plain RET, no stack argument, ECX not read; vtable slot only (data ref 0x0063B73C)
//
//   return [0x006832F4];                                             // EAX = the whole dword (the pristine image holds 0x006832BC, a pointer into .data; it is only returned, never dereferenced here)
//
// Global read: 0x006832F4 (4 bytes, declared in the lab test). Verified in the function lab (tests/lab/FUN_004070e0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_004070e0(void* /*ecx*/, void* /*edx*/) {
    return h2::g<uint32_t>(0x006832F4);
}

} // namespace h2::impl
