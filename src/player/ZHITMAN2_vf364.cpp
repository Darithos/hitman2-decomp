// ZHITMAN2 vtable slot 364 -- 0x0051F5E0 -- clear this->0x1175, run two helpers, then copy the dword at g_pSysInterface+0x38 into this->0xD7A.
//
//   uint32_t __thiscall ZHITMAN2_vf364(ZHITMAN2* this);          // plain RET; EAX = g_pSysInterface + 0x38 (the ADDRESS of the source dword)
//
// this->0x1175 = 0 (byte);
// if (0x0051DE70(this /*ECX*/) & 0xFF) 0x0045EDA0(this /*ECX*/);   // both __thiscall without stack args; only AL of the first one is tested, the result of the second is ignored
// src = [0x006A8C64] + 0x38;                                       // g_pSysInterface (global POINTER, read once; NOT dereferenced for the address)
// dst = this + 0xD7A;
// if (dst != src) *(uint32_t*)dst = *(uint32_t*)src;               // unaligned dword copy; skipped when the two addresses are equal (aliasing)
// return src;                                                      // EAX = src on every path (`add eax,0x38` is the last write)
//
// Callee-EAX: no call's result reaches EAX (it is overwritten by `mov eax,[g]` after both calls).
// Global read: 0x006A8C64 (pointer value, read once).
// Verified in the function lab (tests/lab/ZHITMAN2_vf364.cpp), including the alias case this+0xD7A == sys+0x38. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZHITMAN2_vf364(void* self, void* /*edx*/) {
    h2::wr<uint8_t>(self, 0x1175, 0u);
    const uint32_t al = h2::callThis<uint32_t>(0x0051DE70, self);
    if ((al & 0xFFu) != 0) h2::callThis<uint32_t>(0x0045EDA0, self);
    const uint32_t src = h2::g<uint32_t>(0x006A8C64) + 0x38u;
    const uint32_t dst = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)) + 0xD7Au;
    if (dst != src) {
        const uint32_t v = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(src)), 0);
        h2::wr<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(dst)), 0, v);
    }
    return src;
}

} // namespace h2::impl
