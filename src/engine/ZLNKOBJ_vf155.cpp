// ZLNKOBJ vtable slot 155 -- 0x0047ECD0 -- pick one of three values for an argument: ask the object at this+0x5C, then the (optional) object at this+0x60 whether they accept `a1`
// (their virtual slot 5, AL = yes/no) and return this+0x64 / this+0x68 for the first one that does; otherwise build and throw away a temporary ZString (virtual slot 113 / 0x5B3060 / 0x5B28D0) and
// return 0.
//
//   uint32_t __thiscall ZLNKOBJ_vf155(ZLNKOBJ* this, uint32_t a1);        // RET 4; EAX = [this+0x64], [this+0x68] or 0 (full dword)
//
//   if (o5c->vf5(a1) (AL))                    return [this+0x64];      // o5c = [this+0x5C], dereferenced unchecked; slot 5 = +0x14, thiscall, ONE stack arg, only AL is tested
//   if (o60 = [this+0x60]) and o60->vf5(a1) (AL)  return [this+0x68];  // o60 may be null (then skipped); read AFTER the first call
//   ZString str;                                                      // 0x80-byte local (the frame: `sub esp,0x80`, then the saved fs:[0] record)
//   r = this.vf113(&str, 1);                                          // slot 113 (+0x1C4), thiscall, TWO stack args (RET 8); the only target in every ZLNKOBJ class is 0x0043C550 (writes EAX on every path: it returns the out pointer)
//   callThis(0x005B3060, r);                                          // `mov eax,[ecx]; ret`: ECX = the result r, result dead
//   callThis(0x005B28D0, &str);                                       // ZString::~ZString(), result dead
//   return 0;                                                         // xor eax,eax
//
// EAX AT THE RET: a full 32-bit load of this+0x64 / this+0x68, or 0: never a callee's EAX, so no callee-EAX concern. The MSVC 6 exception frame (push -1 / handler / fs:[0]) and its
// try-level stores are not reproduced (not observable).
// Verified in the function lab (tests/lab/ZLNKOBJ_vf155.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::rdp;

uint32_t __fastcall ZLNKOBJ_vf155(void* self, void* /*edx*/, uint32_t a1) {
    const void* const o5c = rdp(self, 0x5C);
    if (h2::vcall<uint8_t>(o5c, 5, a1) != 0) return rd<uint32_t>(self, 0x64);
    const void* const o60 = rdp(self, 0x60);
    if (o60 != nullptr) {
        if (h2::vcall<uint8_t>(o60, 5, a1) != 0) return rd<uint32_t>(self, 0x68);
    }
    alignas(4) uint8_t str[0x80];                              // the original's `sub esp,0x80`: the whole block belongs to the ZString local
    const uint32_t r = h2::vcall<uint32_t>(self, 113, static_cast<const void*>(str), 1u);
    h2::callThis<uint32_t>(0x005B3060, reinterpret_cast<const void*>(static_cast<uintptr_t>(r)));
    h2::callThis<uint32_t>(0x005B28D0, str);
    return 0u;
}

} // namespace h2::impl
