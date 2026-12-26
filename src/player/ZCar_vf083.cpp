// ZCar vtable slot 83 -- 0x005901F0 -- base update, then ask the scene's CCom for a named reference and store its converted pointer at this+0x1037.
//
//   uint32_t __thiscall ZCar_vf083(ZCar* this);               // plain RET (no stack args); EAX = the result of 0x00424330 (= the value stored at this+0x1037)
//
// 0x005954F0(this);                                           // __thiscall (jmp 0x00592780), no stack args; result dropped
// com = 0x00422270([[0x006A8C64] + 0x98]);                    // GetSceneCom: lea eax,[ecx+0x1C4B] (full EAX); g_pSysInterface is a pointer global read unchecked
// local = 0;                                                  // the 4-byte stack slot made by `push ecx` (the only room the original has for the out value)
// com.vf34(0x00684EB4, &local);                               // vtable +0x88, __thiscall, TWO stack args (RET 8): C args (address of the global 0x00684EB4, out pointer); result ignored
// r = 0x00424330([[0x006A8C64] + 0x98], local);               // GeomRefToPtr, __thiscall, ONE stack arg; g_pSysInterface is RE-READ here
// this->0x1037 = r;                                           // an unaligned dword store
// return r;
//
// Callee-EAX: 0x00424330 is `mov ecx,[ecx+4]; jmp 0x00428470`, and 0x00428470 writes the full EAX on both of its paths (0, or [eax+0x54]) - a plain call keeps the result.
// 0x00422270 is a single `lea eax,[ecx+0x1c4b]; ret`: the full EAX. The vf34 result is overwritten (`mov eax,[0x6a8c64]`), 0x005954F0's too, so neither reaches EAX.
// Global read (twice): 0x006A8C64 (pointer). Address-of: 0x00684EB4.
// Verified in the function lab (tests/lab/ZCar_vf083.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZCar_vf083(void* self, void* /*edx*/) {
    h2::callThis<uint32_t>(0x005954F0, self);
    const void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const void* const com = reinterpret_cast<const void*>(static_cast<uintptr_t>(h2::callThis<uint32_t>(0x00422270, engine)));
    uint32_t local = 0;
    h2::vcall<uint32_t>(com, 34, static_cast<const void*>(h2::gaddr(0x00684EB4)), &local);
    const uint32_t value = local;
    const void* const engine2 = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t r = h2::callThis<uint32_t>(0x00424330, engine2, value);
    h2::wr<uint32_t>(self, 0x1037, r);
    return r;
}

} // namespace h2::impl
