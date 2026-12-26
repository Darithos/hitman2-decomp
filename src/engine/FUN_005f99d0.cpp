// FUN_005f99d0 -- 0x005F99D0 -- destroy the 4 embedded 0x5B-byte elements at this+0x10: run the vector-destructor iterator 0x005A1483 with the element destructor 0x005FAAF0 (caller 0x005F9948).
//
//   uint32_t __thiscall FUN_005f99d0(void* this);    // plain RET, no stack argument; EAX = the result of 0x005A1483
//
//   return 0x005A1483(this + 0x10, 0x5B, 4, 0x005FAAF0);     // __stdcall, RET 0x10: (array, element size, count, element destructor); ECX = this+0x10 is loaded but not read by the callee
//
// Callee EAX (R1): 0x005A1483 (the MSVC `__ehvec_dtor` helper) writes EAX at its very first opportunity (`mov eax,fs:[0]`), then returns the EAX the last element-destructor call left (the
// loop runs 4 times; the destructor 0x005FAAF0 ends with the result of 0x005F4400): it never hands the caller's entry EAX back, so a plain call is right (no entryEax, no preload).
// Verified in the function lab (tests/lab/FUN_005f99d0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005f99d0(void* self, void* /*edx*/) {
    return h2::callStd<uint32_t>(0x005A1483, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)) + 0x10u, 0x5Bu, 4u, 0x005FAAF0u);
}

} // namespace h2::impl
