// FUN_0056d040 -- 0x0056D040 -- ask the engine's embedded object (engine + 0x1C4B) for the handle named by the string at 0x0068DD58 and resolve it through 0x0040D7D0 (levelcontrol_if.cpp).
//
//   uint32_t __thiscall FUN_0056d040(void);       // plain RET, no stack argument, ECX not read; EAX = the result of 0x0040D7D0, or 0 when the handle is 0
//
//   sys = [0x006A8C64];                            // g_pSysInterface (read unchecked)
//   obj = 0x00422270(sys->0x98);                   // __thiscall, plain RET: `lea eax,[ecx+0x1C4B]`, so obj = [sys+0x98] + 0x1C4B and EAX = obj (all of EAX)
//   local = 0;                                     // the original's only local: 4 bytes (`push ecx` at entry); its address is passed to the virtual call
//   obj.vf34(0x0068DD58, &local);                  // `mov edx,[eax] ; push &local ; push 0x68DD58 ; mov ecx,eax ; call [edx+0x88]`: slot 0x88/4 = 34 of the object's vtable (class not stored here),
//                                                  // 2 stack arguments popped by the callee (the next instruction reads [esp] = local again); result dropped
//   if (local == 0) return 0;                      // `xor eax,eax`
//   return 0x0040D7D0(local);                      // __thiscall, plain RET (writes EAX on both paths): the result is EAX
//
// Callee-EAX: the virtual call's result is dead (EAX is rewritten by `xor eax,eax` or by 0x0040D7D0, which writes it on every path). Verified in the function lab (tests/lab/FUN_0056d040.cpp).
// Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0056d040(void* /*self*/, void* /*edx*/) {
    void* const sys = h2::gp(0x006A8C64);
    void* const eng = h2::rdp(sys, 0x98);
    const uint32_t obj = h2::callThis<uint32_t>(0x00422270, eng);
    volatile uint32_t local = 0;
    h2::vcall<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(obj)), 34, 0x0068DD58u, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&local)));
    const uint32_t handle = local;
    if (handle == 0) return 0u;
    return h2::callThis<uint32_t>(0x0040D7D0, reinterpret_cast<void*>(static_cast<uintptr_t>(handle)));
}

} // namespace h2::impl
