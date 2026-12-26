// ZLNKWHANDS vtable slot 278 -- 0x00482D90 -- update the hands state after the engine reference `a` changed (pass it through vf271 with the state code that fits).
//
//   uint32_t __thiscall ZLNKWHANDS_vf278(ZLNKWHANDS* this, uint32_t a);          // RET 4; EAX = see below
//
// ebx = 0x00424330([0x006A8C64]->0x98 /*ECX*/, a);                              // GeomRefToPtr, __thiscall, 1 stack arg
// edi = this.vf309();  ebp = this.vf308();                                       // vtable +0x4D4 then +0x4D0, no stack args
// if (ebx == edi) return ebp;                                                    // EAX = the vf308 result
// if (ebx != 0 && ebx == ebp) return this.vf271(0xB, 0);                         // vtable +0x43C, 2 stack args; EAX = its result
// if (edi != 0) {
//     o = edi.vf177();                                                           // vtable +0x2C4 (unchecked result)
//     if (o.vf187() == 0) this.vf271(6, 0);                                      // vtable +0x2EC
//     else { o = edi.vf177();  if (o.vf185() == 2 || ebp != 0) this.vf271(0xA, 0); else this.vf271(0xB, ebp /* == 0 */); }      // vtable +0x2E4
// }
// if (a == 0) return 0;                                                          // EAX = a = 0
// return this.vf271(8, a);
// Callee-EAX: the returned results are vf308 (this-receiver, one target, writes all of EAX) and vf271 (two targets 0x00480990 + one other; the audit finds neither leaky), so plain calls are exact.
// INTERNAL pointer results of slots 177 (4 classes with an EAX-preserving target) and 185/187 (used only as object pointer / compared) are used as the original uses them, without preloading EAX: the exposure
// is the same as in all earlier waves (listed in the hand-back).
// Global read: 0x006A8C64 (pointer, read once; the engine object at +0x98 is only passed on). Verified in tests/lab/ZLNKWHANDS_vf278.cpp. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZLNKWHANDS_vf278(void* self, void* /*edx*/, uint32_t a) {
    const void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t ebx = h2::callThis<uint32_t>(0x00424330, eng, a);
    const uint32_t edi = h2::vcall<uint32_t>(self, 309);
    const uint32_t ebp = h2::vcall<uint32_t>(self, 308);
    if (ebx == edi) return ebp;
    if (ebx != 0u && ebx == ebp) return h2::vcall<uint32_t>(self, 271, 0xBu, 0u);
    if (edi != 0u) {
        const void* const edip = reinterpret_cast<const void*>(static_cast<uintptr_t>(edi));
        const void* o = h2::vcall<const void*>(edip, 177);
        const uint32_t r = h2::vcall<uint32_t>(o, 187);
        if (r == 0u) {
            h2::vcall<uint32_t>(self, 271, 6u, r);
        } else {
            o = h2::vcall<const void*>(edip, 177);
            const uint32_t s = h2::vcall<uint32_t>(o, 185);
            if (s == 2u || ebp != 0u) h2::vcall<uint32_t>(self, 271, 0xAu, 0u);
            else h2::vcall<uint32_t>(self, 271, 0xBu, ebp);
        }
    }
    if (a == 0u) return 0u;
    return h2::vcall<uint32_t>(self, 271, 8u, a);
}

} // namespace h2::impl
