// ZItemContainer vtable slot 229 -- 0x00479AF0 -- if this->0x10C is non-zero, convert it through g_pSysInterface+0x98 with 0x00424330 (GeomRefToPtr); the result is
// returned only when non-zero, else 0.
//
//   uint32_t __thiscall ZItemContainer_vf229(ZItemContainer* this, uint32_t arg);   // RET 4 (the argument is popped, never read); EAX as below
//
// v = this->0x10C;
// if (v == 0) return 0;                              // XOR EAX,EAX
// sys = [0x006A8C64];                                // g_pSysInterface (global POINTER, used unchecked)
// r = 0x00424330(sys->0x98 /*ECX*/, v);              // __thiscall, 1 stack arg
// return r != 0 ? r : 0;                             // TEST EAX,EAX / JNZ / XOR EAX,EAX
// Callee-EAX: 0x00424330 writes the full EAX on every path (same callee as src/items/ZItem_vf177.cpp).
// Global read: 0x006A8C64 (pointer; the test gives it a mock block).
// Verified in the function lab (tests/lab/ZItemContainer_vf229.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZItemContainer_vf229(void* self, void* /*edx*/, uint32_t /*arg*/) {
    const uint32_t v = h2::rd<uint32_t>(self, 0x10C);
    if (v == 0) return 0u;
    const void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t r = h2::callThis<uint32_t>(0x00424330, helper, v);
    return r != 0 ? r : 0u;
}

} // namespace h2::impl
