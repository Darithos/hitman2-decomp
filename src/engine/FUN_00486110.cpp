// FUN_00486110 -- 0x00486110 -- zpathfinderblocker.cpp: convert the geometry pointer stored at this+6 into a reference with the helper object of the system interface, let the object a1 refine it
// through virtual slot 70 (an out-parameter), and return whether a non-null reference results.
//
//   uint32_t __thiscall FUN_00486110(void* this, void* a1);   // RET 4; EAX = (r & 0xFFFFFF00) | (r != 0), r = the 4-byte local after the virtual call (`setnz al` writes only AL)
//
//   r = 0x00424310(g_pSysInterface->0x98 /*ECX*/, this->0x06) ;       // GeomPtrToRef, __thiscall, 1 stack arg, RET 4 (tail `jmp 0x004283E0`); writes all of EAX on every path
//   a1->vf70((uint16_t)this->0x04, &r, 0) ;                           // `call [edx+0x118]`, 3 stack args (word zero-extended, address of the local, 0); the local is an out-parameter
//   return (r & 0xFFFFFF00) | (r != 0) ;                             // mov eax,[esp+4] ; test ; setnz al
//
// Receiver of slot 70: the object a1 (a pointer argument; its class cannot be read from this function) -> `receiver unknown slot 70`. The call result is not used. The pushes before the call
// (3) are exactly what a 3-argument callee pops, and the original reads the local at [esp+4] again afterwards (a balanced stack is assumed by the compiled code).
// Global: g_pSysInterface 0x006A8C64 read once (unchecked pointer). Verified in tests/lab/FUN_00486110.cpp. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00486110(void* self, void* /*edx*/, void* a1) {
    const uint32_t ptr = h2::rd<uint32_t>(self, 0x06);
    const void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
    volatile uint32_t r = h2::callThis<uint32_t>(0x00424310, helper, ptr);          // the local the callee may overwrite through the pointer
    const uint32_t w = h2::rd<uint16_t>(self, 0x04);
    h2::vcall<uint32_t>(a1, 70, w, const_cast<uint32_t*>(&r), 0u);                  // vtable 0x118 / 4; receiver class unknown
    const uint32_t v = r;
    return (v & 0xFFFFFF00u) | (v != 0u ? 1u : 0u);
}

} // namespace h2::impl
