// ZItem vtable slot 174 -- 0x00474350 -- if this->0x68 is non-zero, convert it through g_pSysInterface+0x98 with 0x00424330 (GeomRefToPtr); else return 0.
//
//   uint32_t __thiscall ZItem_vf174(ZItem* this);   // RET 0; EAX = this->0x68 (= 0) on the early path, else the result of 0x00424330
//
// v = this->0x68;
// if (v == 0) return v;                              // EAX = 0 (the loaded field)
// sys = [0x006A8C64];                                // g_pSysInterface (global POINTER, used unchecked)
// return 0x00424330(sys->0x98 /*ECX*/, v);           // __thiscall, 1 stack arg
// Callee-EAX: 0x00424330 writes the full EAX on every path (same callee as src/items/ZItem_vf177.cpp).
// Global read: 0x006A8C64 (pointer; the test gives it a mock block).
// Verified in the function lab (tests/lab/ZItem_vf174.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZItem_vf174(void* self, void* /*edx*/) {
    const uint32_t v = h2::rd<uint32_t>(self, 0x68);
    if (v == 0) return v;
    const void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
    return h2::callThis<uint32_t>(0x00424330, helper, v);
}

} // namespace h2::impl
