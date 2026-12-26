// FUN_005d5e60 -- 0x005D5E60 -- getter (SDL script engine class, vtable data reference 0x00661048 only): the byte at +0x18 of the object that the pointer at this+0xc points at.
//
//   uint32_t __thiscall FUN_005d5e60(void* this);      // plain RET, no stack argument (vtable slot only, no direct caller)
//
//   mov eax,[ecx+0xc] ; mov ecx,[eax] ; mov al,[ecx+0x18] ; ret
//   x = [this+0xc] ;  inner = [x] ;  al = [inner+0x18] ;
//   return (x & 0xFFFFFF00) | al ;     // EAX bits 8..31 are the pointer x (EAX was loaded with it and only AL is replaced): NOT a clean byte, NOT the caller's EAX
//
// Verified in the function lab (tests/lab/FUN_005d5e60.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005d5e60(void* self, void* /*edx*/) {
    const uint32_t x = h2::rd<uint32_t>(self, 0xC);
    const void* inner = h2::rdp(reinterpret_cast<const void*>(static_cast<uintptr_t>(x)), 0);
    const uint8_t al = h2::rd<uint8_t>(inner, 0x18);
    return (x & 0xFFFFFF00u) | al;
}

} // namespace h2::impl
