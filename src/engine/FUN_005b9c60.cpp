// FUN_005b9c60 -- 0x005B9C60 -- copy one (unaligned) dword: dst[+0x11] = src[+0x11]; returns src. (zstdlib; held only by vtable data 0x0065F60C and 0x0065F71C, no direct caller)
//
//   uint32_t FUN_005b9c60(void* dst, void* src);        // RET 8, ECX is never read: __stdcall-shaped (as a vtable slot it is entered like a __thiscall with two stack arguments)
//
//   mov eax,[esp+8] ; ecx,[eax+0x11] ; edx,[esp+4] ; [edx+0x11] = ecx ; ret 8
//
// EAX = src (the second stack argument; `mov eax,[esp+8]`, full EAX). Reads src+0x11 first, then writes dst+0x11 (dst and src may overlap).
// Convention from the asm (RET 8, ECX not read before it is written); there is no direct caller to confirm the arity, so the pop count RET 8 is the evidence.
// Verified in the function lab (tests/lab/FUN_005b9c60.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005b9c60(void* /*ecx*/, void* /*edx*/, void* dst, void* src) {
    const uint32_t v = h2::rd<uint32_t>(src, 0x11);
    h2::wr<uint32_t>(dst, 0x11, v);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(src));
}

} // namespace h2::impl
