// ZIKLNKOBJ vtable slot 250 -- 0x00471F60 -- when the sound/script system is up (g_pSysInterface->0x189C != 0) and `arg` is non-null, forward (this->8, this->8 + 0x24, arg, 0, 0, 0) to 0x00441320.
//
//   uint32_t __thiscall ZIKLNKOBJ_vf250(ZIKLNKOBJ* this, void* arg);          // RET 4; EAX = 0, or the result of 0x00441320
//
// if (sys->0x189C == 0 || arg == 0) return 0;                       // xor eax,eax   (g_pSysInterface: global POINTER, used unchecked; the field is tested)
// obj = this->8;
// A = this.vf9();                                                   // vtable +0x24, __thiscall, NO stack args: MSVC pushed the six arguments of 0x00441320 before evaluating its `this`,
//                                                                   // and the method returns with a plain RET (0x0043EDE0 -> 0x005BDA20: only reads ECX); A becomes ECX of the next call
// return 0x00441320(A /*ECX*/, obj, obj + 0x24, arg, 0, 0, 0);      // __thiscall, 6 stack args (RET 24: it pops the six words pushed before the virtual call)
//
// Callee-EAX: A (slot 9) only feeds ECX (not EAX). The returned EAX is the result of 0x00441320, which writes all of EAX on every path (xor eax,eax / mov eax,[esp+0x28] = 0 / EBP = a non-null
// check / `mov eax,ebp`), so a plain call keeps it. Slot 9 resolves to 0x0043EDE0 in every class of the hierarchy (data/vtables_raw.json).
// Global read: 0x006A8C64 (pointer, read once).
// Verified in the function lab (tests/lab/ZIKLNKOBJ_vf250.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZIKLNKOBJ_vf250(void* self, void* /*edx*/, void* arg) {
    const void* const sys = h2::gp(0x006A8C64);
    if (h2::rd<uint32_t>(sys, 0x189C) == 0) return 0u;
    if (arg == nullptr) return 0u;
    const uint32_t obj = h2::rd<uint32_t>(self, 0x8);
    const uint32_t a = h2::vcall<uint32_t>(self, 9);
    return h2::callThis<uint32_t>(0x00441320, reinterpret_cast<const void*>(static_cast<uintptr_t>(a)), obj, obj + 0x24u,
                                  static_cast<uint32_t>(reinterpret_cast<uintptr_t>(arg)), 0u, 0u, 0u);
}

} // namespace h2::impl
