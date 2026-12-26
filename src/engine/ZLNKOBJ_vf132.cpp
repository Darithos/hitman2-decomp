// ZLNKOBJ vtable slot 132 -- 0x0047ED70 -- look up a value for `a1` through slot 130 (a temporary ZString is built and discarded when the lookup finds nothing) and forward it with three more
// arguments and the constant 1.0f to slot 133.
//
//   uint32_t __thiscall ZLNKOBJ_vf132(ZLNKOBJ* this, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4);        // RET 0x10; EAX = the result of this.vf133(...)
//
//   e = this.vf130(a1);                                   // slot 130 (+0x208), thiscall, ONE stack arg (RET 4); full EAX kept in EDI (zero test + passed on); the only target is 0x0047C630
//   if (e == 0) {                                         // (it writes EAX on every path: `xor eax,eax` or a callee's result)
//       ZString str;                                      // 0x80-byte local (frame: `sub esp,0x80`, then the saved fs:[0] record)
//       r = this.vf113(&str, 1);                          // slot 113 (+0x1C4), thiscall, TWO stack args; the only target in every ZLNKOBJ class is 0x0043C550 (returns the out pointer)
//       callThis(0x005B3060, r);                          // `mov eax,[ecx]; ret`, ECX = r, result dead
//       callThis(0x005B28D0, &str);                       // ZString::~ZString(), result dead
//   }
//   return this.vf133(e, a2, a3, a4, 0x3F800000);         // slot 133 (+0x214), thiscall, FIVE stack args (RET 0x14); the vtable is re-read here (after the calls above)
//
// EAX AT THE RET: the result of the virtual call. Receiver is `this`, so the targets are the slot-133 methods of ZLNKOBJ and its descendants: 0x0047EE20 (ZLNKOBJ and most) and 0x004664C0
// (ZActor, ZTRACKLNKHM2). Read in their asm / checked with tools/audit_callee_eax.py: both write EAX on every path (0x0047EE20: `mov eax,edi` at its single ret; 0x004664C0: `xor eax,eax` or
// the tail result of 0x0047EE20), so a plain virtual call returns the original's EAX. The MSVC 6 exception frame (push -1 / handler / fs:[0]) and its try-level stores are not reproduced.
// Verified in the function lab (tests/lab/ZLNKOBJ_vf132.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZLNKOBJ_vf132(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4) {
    const uint32_t e = h2::vcall<uint32_t>(self, 130, a1);
    if (e == 0u) {
        alignas(4) uint8_t str[0x80];                          // the original's `sub esp,0x80`: the whole block belongs to the ZString local
        const uint32_t r = h2::vcall<uint32_t>(self, 113, static_cast<const void*>(str), 1u);
        h2::callThis<uint32_t>(0x005B3060, reinterpret_cast<const void*>(static_cast<uintptr_t>(r)));
        h2::callThis<uint32_t>(0x005B28D0, str);
    }
    return h2::vcall<uint32_t>(self, 133, e, a2, a3, a4, 0x3F800000u);
}

} // namespace h2::impl
