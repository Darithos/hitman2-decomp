// FUN_0040e4f0 -- 0x0040E4F0 -- actions.cpp: walk the enumerator object at this+4; for every entry ask this (vf70) for something with the argument and, when it gives a non-zero value, hand it to the entry's first member (vf21).
//
//   uint32_t __thiscall FUN_0040e4f0(void* this, uint32_t a1);   // RET 4; EAX = the caller's EAX when this+4 == 0, else 0 (the loop ends on a 0 vf21 result)
//
//   e = [this+4];  if (e == 0) return entryEax;               // `jz` to the epilogue with EAX untouched -> second parameter entryEax
//   e.vf18(&buf);                                              // call [vt+0x48], one stack arg (12-byte local, `sub esp,0xC`), result ignored
//   edi = [this+4].vf21(&buf);                                 // call [vt+0x54], one stack arg; [this+4] re-read
//   while (edi != 0) {
//       r = this.vf70(a1);                                     // call [vt+0x118], ECX = this, one stack arg (0x0040D900-family, RET 4)
//       if (r != 0) { y = [edi]; y.vf21(r); }                  // mov ecx,[edi] ; mov edx,[ecx] ; push eax ; call [edx+0x54]: result ignored
//       edi = [this+4].vf21(&buf);
//   }
//   return 0;                                                  // EAX = edi = 0 on every exit of the loop
//
// Slots: this+4 holds an enumerator (class not known: slot = offset/4, 18 and 21 take one buffer pointer); slot 70 is of this's own vtable (receiver unknown: the stored vtable is not in this function; the
// one call pushes one argument and nothing is left over). Frame room: the original's 12 bytes (R2); the mocks fill all 12. Not callee-EAX-sensitive: the only EAX that survives is a tested 0.
// Verified in the function lab (tests/lab/FUN_0040e4f0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0040e4f0(void* self, uint32_t entryEax, uint32_t a1) {
    void* e = h2::rdp(self, 4);
    if (e == nullptr) return entryEax;
    uint8_t buf[0xC];
    h2::vcall<uint32_t>(e, 18, static_cast<void*>(buf));
    e = h2::rdp(self, 4);
    void* edi = reinterpret_cast<void*>(h2::vcall<uint32_t>(e, 21, static_cast<void*>(buf)));
    while (edi != nullptr) {
        const uint32_t r = h2::vcall<uint32_t>(self, 70, a1);
        if (r != 0u) {
            void* const y = h2::rdp(edi, 0);
            h2::vcall<uint32_t>(y, 21, r);
        }
        e = h2::rdp(self, 4);
        edi = reinterpret_cast<void*>(h2::vcall<uint32_t>(e, 21, static_cast<void*>(buf)));
    }
    return 0u;
}

} // namespace h2::impl
