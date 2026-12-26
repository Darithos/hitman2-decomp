// ZTRACKLNKHM2 vtable slot 410 -- 0x0050AAC0 -- resolve a geometry reference through the engine object and return the object when it answers a class query (vtable slot 115).
//
//   uint32_t __thiscall ZTRACKLNKHM2_vf410(ZTRACKLNKHM2* this, uint32_t geomRef);         // RET 4; EAX = object pointer or 0 (full EAX)
//
// obj = 0x00424330([g_pSysInterface]->0x98 /*ECX*/, geomRef);       // GeomRefToPtr, __thiscall, 1 stack arg; `this` is not used
// if (!obj) return 0;
// al = obj.vf115(0x1007D3);                                          // vtable +0x1CC, 1 stack arg; only AL is tested (neg al; sbb eax,eax)
// return al ? obj : 0;                                               // `neg al; sbb eax,eax; and eax,esi`: all of EAX is 0 or obj
// Callee-EAX: 0x00424330 = `mov ecx,[ecx+4]; jmp 0x00428470`, which writes the full EAX on both paths (0, or [eax+0x54]); its result is only kept in ESI here.
// The slot-115 result is reduced to AL (uint8_t return), so no partial-EAX issue reaches the return value.
// Global read: 0x006A8C64 (pointer, read once). Verified in the function lab (tests/lab/ZTRACKLNKHM2_vf410.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZTRACKLNKHM2_vf410(void* /*self*/, void* /*edx*/, uint32_t geomRef) {
    void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    void* const obj = h2::callThis<void*>(0x00424330, eng, geomRef);
    if (!obj) return 0u;
    const uint8_t al = h2::vcall<uint8_t>(obj, 115, 0x001007D3u);
    return al ? static_cast<uint32_t>(reinterpret_cast<uintptr_t>(obj)) : 0u;
}

} // namespace h2::impl
