// ZLNKWHANDS vtable slot 329 -- 0x00481810 -- resolve the object behind `x` through three virtual calls and the engine helper; returns the engine-side object when it accepts flag 0x1007D8, else 0.
//
//   uint32_t __thiscall ZLNKWHANDS_vf329(ZLNKWHANDS* this, ZObj* x);          // RET 4; EAX = 0 or the pointer returned by 0x00424330 (see below)
//
// if (this->0x40F == 0) return 0;                                            // unaligned dword field (a pointer); EAX = 0
// a = x.vf203();                      if (a == 0) return 0;                  // vtable +0x32C; EAX = a = 0
// if ((a.vf193() & 0xFF) == 0) return 0;                                     // vtable +0x304, only AL is tested
// r = a.vf200(0);                                                            // vtable +0x320, 1 stack arg
// h = this->0x40F;  r2 = h.vf33(r, 0);  if (r2 == 0) return 0;               // vtable +0x84, 2 stack args; the pointer field is RE-READ after the calls
// e = 0x00424330([0x006A8C64]->0x98 /*ECX*/, r2);  if (e == 0) return 0;     // GeomRefToPtr, __thiscall, 1 stack arg
// return (e.vf115(0x1007D8) & 0xFF) ? e : 0;                                 // vtable +0x1CC, 1 stack arg; `neg al; sbb eax,eax; and eax,esi`: a FULL EAX (0 or e)
// Callee-EAX: every path ends with a full-EAX value: 0 (xor eax,eax, or a null pointer that was just tested: EAX == that pointer == 0) or e & mask. The virtual results are only tested
// (AL for vf193 / vf115) or passed on, never returned as they come, so a callee that leaves EAX untouched cannot change the returned value. (The audit lists slots 203/200/33 as having leaky
// targets in other classes: their results are used as pointers/values here exactly like the original uses them; a plain call is exact except for those classes' EAX-preserving paths.)
// Global read: 0x006A8C64 (pointer, read once, only on the last third of the function; the engine object at +0x98 is only passed on). Verified in tests/lab/ZLNKWHANDS_vf329.cpp. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZLNKWHANDS_vf329(void* self, void* /*edx*/, void* x) {
    if (h2::rd<uint32_t>(self, 0x40F) == 0u) return 0u;
    void* const a = h2::vcall<void*>(x, 203);
    if (a == nullptr) return 0u;
    if ((h2::vcall<uint32_t>(a, 193) & 0xFFu) == 0u) return 0u;
    const uint32_t r = h2::vcall<uint32_t>(a, 200, 0u);
    const void* const h = h2::rdp(self, 0x40F);                                // re-read after the calls
    const uint32_t r2 = h2::vcall<uint32_t>(h, 33, r, 0u);
    if (r2 == 0u) return 0u;
    const void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    void* const e = h2::callThis<void*>(0x00424330, eng, r2);
    if (e == nullptr) return 0u;
    const bool ok = (h2::vcall<uint32_t>(e, 115, 0x1007D8u) & 0xFFu) != 0u;
    return ok ? static_cast<uint32_t>(reinterpret_cast<uintptr_t>(e)) : 0u;
}

} // namespace h2::impl
