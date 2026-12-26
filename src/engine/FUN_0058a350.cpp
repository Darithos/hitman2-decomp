// FUN_0058a350 -- 0x0058A350 -- tracklink_if.cpp: run the parent's work (0x005DE790), then look an engine object up by the id stored at this+0x0C and hand it to a method of the object at
// arg1+0x15 (a stream-like helper).
//
//   uint32_t __thiscall FUN_0058a350(void* this, void* a1, uint32_t a2);     // RET 8; EAX = the result of 0x0042BDC0 (its `mov eax,esi` = the ECX it was given: all of EAX)
//
//   0x005DE790(this, a1, a2);                                  // __thiscall, RET 8 (pushed as a2, a1: a1 on top); result ignored
//   id  = [this+0x0C];                                         // read AFTER the call
//   sys = [0x006A8C64];                                        // g_pSysInterface, read after the call
//   sub = [a1+0x15];                                           // odd offset (packed): read after the call; a1 is kept in EDI across it
//   obj = 0x00424310([sys+0x98], id);                          // __thiscall, RET 4 (`mov ecx,[ecx+4] ; jmp 0x004283E0`: writes EAX first)
//   return 0x0042BDC0(sub, obj);                               // __thiscall (ECX = sub), RET 4
//
// Callee-EAX (R1): 0x0042BDC0 ends `mov eax,esi ; ret 4` (all of EAX = its ECX), so its result is returned as it is: no preload thunk needed.
// Global: 0x006A8C64 (pointer, read once). Verified in the function lab (tests/lab/FUN_0058a350.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0058a350(void* self, void* /*edx*/, void* a1, uint32_t a2) {
    h2::callThis<uint32_t>(0x005DE790, self, a1, a2);
    const uint32_t id = h2::rd<uint32_t>(self, 0x0C);
    void* const sys = h2::gp(0x006A8C64);
    void* const sub = h2::rdp(a1, 0x15);
    void* const eng = h2::rdp(sys, 0x98);
    const uint32_t obj = h2::callThis<uint32_t>(0x00424310, eng, id);
    return h2::callThis<uint32_t>(0x0042BDC0, sub, obj);
}

} // namespace h2::impl
