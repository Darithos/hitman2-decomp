// FUN_0041a900 -- 0x0041A900 -- vtable slot 49 of the two heap-wrapper classes at 0x0063C13C / 0x0063C21C -- handle table lookup: if the handle is a live
// entry of the handle pool [this+4], return the table entry [this+0x28][(pool->mask & handle)].
//
//   uint32_t __thiscall FUN_0041a900(void* this, uint32_t handle);     // RET 4; EAX = 0 or the table entry (a FULL dword: `xor eax,eax` / `mov eax,[eax+edx*4]`)
//
//   if (handle == 0) return 0;
//   pool = [this+4];  if ((pool->vf005(handle) & 0xFF) == 0) return 0;   // vtable slot 5 (+0x14) of the pool object, __thiscall, 1 stack arg, only AL is tested
//   pool = [this+4];  mask = [pool+0x10];  tbl = [this+0x28];  return tbl[(mask & handle)];   // [this+4] is re-read after the call
// The pool object is the class made at 0x0041A86B (ctor 0x005B0130, vtable 0x0065F244); its slot 5 is 0x005B02F0 (RET 4, leaves a partial EAX = setz al, which is
// never returned here: both exits overwrite EAX). Convention confirmed from the vtable data refs (no direct caller: vtable-only, ECX = this).
// Verified in the function lab (tests/lab/FUN_0041a900.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall FUN_0041a900(void* self, void* /*edx*/, uint32_t handle) {
    if (handle == 0) return 0u;
    const uint32_t r = h2::vcall<uint32_t>(rdp(self, 4), 5, handle);
    if ((r & 0xFFu) == 0) return 0u;
    const uint32_t mask = rd<uint32_t>(rdp(self, 4), 0x10);
    return rd<uint32_t>(rdp(self, 0x28), static_cast<uintptr_t>(mask & handle) * 4);
}

} // namespace h2::impl
