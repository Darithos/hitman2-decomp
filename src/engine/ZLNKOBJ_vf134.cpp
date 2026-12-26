// ZLNKOBJ vtable slot 134 -- 0x0047EFB0 -- look up a value for `a1` through slot 130 (a temporary ZString is built and discarded when the lookup finds nothing) and forward it with `a2` to slot 135.
//
//   uint32_t __thiscall ZLNKOBJ_vf134(ZLNKOBJ* this, uint32_t a1, uint32_t a2);        // RET 8; EAX = the result of this.vf135(...)
//
//   e = this.vf130(a1);                                   // slot 130 (+0x208), thiscall, ONE stack arg (RET 4); full EAX kept in EDI (zero test + passed on); the only target is 0x0047C630
//   if (e == 0) {                                         // (it writes EAX on every path: `xor eax,eax` or a callee's result)
//       ZString str;                                      // 0x80-byte local (frame: `sub esp,0x80`, then the saved fs:[0] record)
//       r = this.vf113(&str, 1);                          // slot 113 (+0x1C4), thiscall, TWO stack args; the only target in every ZLNKOBJ class is 0x0043C550 (returns the out pointer)
//       callThis(0x005B3060, r);                          // `mov eax,[ecx]; ret`, ECX = r, result dead
//       callThis(0x005B28D0, &str);                       // ZString::~ZString(), result dead
//   }
//   return this.vf135(e, a2);                             // slot 135 (+0x21C), thiscall, TWO stack args (RET 8); the vtable is re-read here (after the calls above)
//
// EAX AT THE RET: the result of the virtual call. Receiver is `this`, so the target is the slot-135 method of ZLNKOBJ and its descendants: 0x0047F050 in every vtable (a thunk:
// `call [vt+0x214]; ret 8`, whose callee is slot 133 = 0x0047EE20 / 0x004664C0, both writing EAX on every path; tools/audit_callee_eax.py: not leaky). A plain virtual call returns the
// original's EAX. The MSVC 6 exception frame (push -1 / handler / fs:[0]) and its try-level stores are not reproduced.
// Verified in the function lab (tests/lab/ZLNKOBJ_vf134.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZLNKOBJ_vf134(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    const uint32_t e = h2::vcall<uint32_t>(self, 130, a1);
    if (e == 0u) {
        alignas(4) uint8_t str[0x80];                          // the original's `sub esp,0x80`: the whole block belongs to the ZString local
        const uint32_t r = h2::vcall<uint32_t>(self, 113, static_cast<const void*>(str), 1u);
        h2::callThis<uint32_t>(0x005B3060, reinterpret_cast<const void*>(static_cast<uintptr_t>(r)));
        h2::callThis<uint32_t>(0x005B28D0, str);
    }
    return h2::vcall<uint32_t>(self, 135, e, a2);
}

} // namespace h2::impl
