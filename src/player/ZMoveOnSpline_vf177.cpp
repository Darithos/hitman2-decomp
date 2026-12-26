// ZMoveOnSpline vtable slot 177 -- 0x00592AF0 -- resolve a reference with SRefToPtr and, if it names an object, run the two helpers 0x00454440 / 0x00454420 on it.
//
//   uint32_t __thiscall ZMoveOnSpline_vf177(ZMoveOnSpline* this, uint32_t ref);       // RET 4; EAX = see below
//
// if (ref == 0) return 0;                                        // EAX = ref = 0 (`test eax,eax ; jz` keeps the zero)
// e = 0x004242C0(ref);                                           // SRefToPtr, __stdcall, 1 stack arg (RET 4). The original first loads ECX = [0x006A8C64]->0x98 (a dead read: the callee
//                                                                //  ignores ECX and overwrites it) - not reproduced, it has no observable effect
// if (e == 0) return 0;                                          // EAX = e = 0
// 0x00454440(e /*ECX*/);                                         // __thiscall, no stack args, result ignored
// return 0x00454420(e);                                          // __cdecl, 1 stack arg (the caller does `add esp,4`); EAX = its result
// Callee-EAX: 0x00454420 begins with `mov eax,[esp+4]` (entry EAX is irrelevant) and ends in `call [vtable+0xF4] ; ret`, so its EAX is the virtual method's result for the same argument: calling the
// real 0x00454420 hands the original's EAX back exactly (audit: not leaky). 0x004242C0 writes the whole of EAX (xor eax,eax / the tail jmp's target).
// Global: 0x006A8C64 is read only by the dead `mov ecx,[eax+0x98]`; the callees read it themselves. Verified in the function lab (tests/lab/ZMoveOnSpline_vf177.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZMoveOnSpline_vf177(void* /*self*/, void* /*edx*/, uint32_t ref) {
    if (ref == 0u) return 0u;
    void* const e = h2::callStd<void*>(0x004242C0, ref);
    if (e == nullptr) return 0u;
    h2::callThis<uint32_t>(0x00454440, e);
    return h2::callCdecl<uint32_t>(0x00454420, e);
}

} // namespace h2::impl
