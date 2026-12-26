// ZTRACKLNKHM2 vtable slot 429 -- 0x0050CA70 -- for a non-zero argument, convert it into an object pointer with 0x00424330 (GeomRefToPtr, helper at
// g_pSysInterface+0x98) and clear the byte at +0x20 of that object.
//
//   uint32_t __thiscall ZTRACKLNKHM2_vf429(ZTRACKLNKHM2* this, uint32_t ref);   // RET 4; `this` is not used
//
// if (ref == 0) return ref;                                  // mov eax,[esp+4]; jz: EAX = the argument, 0
// sys = [0x006A8C64];                                        // g_pSysInterface (global POINTER, used unchecked)
// obj = 0x00424330(sys->0x98 /*ECX*/, ref);                  // __thiscall, 1 stack arg (RET 4)
// obj->byte[0x20] = 0;                                       // the original writes through the returned pointer
// return obj;                                                // EAX = the call's result (the byte store does not touch EAX)
//
// Callee-EAX: 0x00424330 leaves a full EAX on every path (see ZWINDOW_vf177.cpp for the chain), so a plain call is exact.
// Global read: 0x006A8C64 (pointer; the test gives it a mock block). Verified in the function lab (tests/lab/ZTRACKLNKHM2_vf429.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZTRACKLNKHM2_vf429(void* /*self*/, void* /*edx*/, uint32_t ref) {
    if (ref == 0) return ref;
    const void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t obj = h2::callThis<uint32_t>(0x00424330, helper, ref);
    h2::wr<uint8_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(obj)), 0x20, 0);
    return obj;
}

} // namespace h2::impl
