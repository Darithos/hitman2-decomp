// FUN_0057e160 -- 0x0057E160 -- resolve a geometry reference through the engine object and return the object when it is derived from class id 0x00200073 (else 0).
// Twin of FUN_0057e120 (other class id). Vtable data reference only (0x0065D964 = slot 19 of the stored vtable 0x0065D918; no direct caller).
//
//   ZGEOM* __thiscall FUN_0057e160(<ECX never read>, uint32_t ref);     // RET 4; EAX = the object or 0 (all of EAX)
//
//   obj = GeomRefToPtr(g_pSysInterface->engine /*[sys+0x98]*/, ref);     // call 0x00424330, thiscall, RET 4 (writes EAX on every path); `[0x006A8C64]` is read once, then `[sys+0x98]`
//   if (!obj) return 0;                                                  // EAX = the call's result = 0
//   al = obj->vf115(0x00200073);                                         // `call [edx+0x1CC]` through the object's own vtable: slot 0x1CC/4 = 115 of every class vtable
//                                                                        //   (data/vtables_raw.json: all 114 classes with 116+ slots hold 0x0043E880 IsDerivedFrom there, RET 4, writes AL only)
//   return al ? obj : 0;                                                 // `neg al ; sbb eax,eax ; and eax,esi`: only AL of the virtual call matters, the SBB rewrites all of EAX
//
// Callee-EAX rule: the virtual call's result reaches EAX only through AL (neg al / sbb rewrites the whole register), so no preload thunk is needed; the lab mock returns junk in the upper bits.
// Verified in the function lab (tests/lab/FUN_0057e160.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_0057e160(void* /*ecx*/, void* /*edx*/, uint32_t ref) {
    void* const sys = h2::gp(0x006A8C64);
    void* const eng = h2::rdp(sys, 0x98);
    void* const obj = h2::callThis<void*>(0x00424330, eng, ref);
    if (!obj) return nullptr;
    const uint32_t r = h2::vcall<uint32_t>(obj, 115, 0x00200073u);    // vtable slot 115 (offset 0x1CC)
    return (static_cast<uint8_t>(r) != 0) ? obj : nullptr;
}

} // namespace h2::impl
