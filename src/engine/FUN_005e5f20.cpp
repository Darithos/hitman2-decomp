// FUN_005e5f20 -- 0x005E5F20 -- copy one dword: [this] = [src]; returns this (a 4-byte assignment operator).
//
//   uint32_t __thiscall FUN_005e5f20(void* this, const void* src);      // RET 4 (callers: ~45 sites, e.g. 0x0046305E `push [..] ; mov ecx,.. ; call`); EAX = this (`mov eax,ecx`, full)
//
//   [this] = [src] ; return this ;       // src == this is possible (self assignment): the dword is read before it is written
//
// Verified in the function lab (tests/lab/FUN_005e5f20.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005e5f20(void* self, void* /*edx*/, const void* src) {
    const uint32_t v = h2::rd<uint32_t>(src, 0);
    h2::wr<uint32_t>(self, 0, v);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
