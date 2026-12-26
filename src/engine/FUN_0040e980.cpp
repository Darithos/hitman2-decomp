// FUN_0040e980 -- 0x0040E980 -- sysfile.cpp (sic, per the queue): search the enumerator at this+4 for the first member that accepts the argument (vf5 of the member returns non-zero in AL).
//
//   uint32_t __thiscall FUN_0040e980(void* this, uint32_t a1);   // RET 4; EAX = the accepting member pointer, or 0 (`xor eax,eax`: all of EAX)
//
//   if (a1 == 0) return 0;   e = [this+4];  if (e == 0) return 0;
//   e.vf18(&buf);                                              // call [vt+0x48], one stack arg (12-byte local, `sub esp,0xC`), result ignored
//   x = [this+4].vf21(&buf);                                   // call [vt+0x54], one stack arg; [this+4] re-read
//   while (x != 0) {
//       m = [x];  if (m.vf5(a1) & 0xFF) return m;              // mov eax,[esi] ; push ebx ; mov ecx,esi ; call [eax+0x14]; `test al,al`: only AL is tested
//       x = [this+4].vf21(&buf);
//   }
//   return 0;
//
// Slots: the enumerator's (this+4) slots 18 / 21 and the member's slot 5; classes not known (slot = offset/4), mock arity from the pushes. EAX is never a callee's raw result (0 or the member pointer).
// Frame room: the original's 12 bytes (R2); the mocks fill all 12.
// Verified in the function lab (tests/lab/FUN_0040e980.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0040e980(void* self, void* /*edx*/, uint32_t a1) {
    if (a1 == 0u) return 0u;
    void* e = h2::rdp(self, 4);
    if (e == nullptr) return 0u;
    uint8_t buf[0xC];
    h2::vcall<uint32_t>(e, 18, static_cast<void*>(buf));
    e = h2::rdp(self, 4);
    void* x = reinterpret_cast<void*>(h2::vcall<uint32_t>(e, 21, static_cast<void*>(buf)));
    while (x != nullptr) {
        void* const m = h2::rdp(x, 0);
        if ((h2::vcall<uint32_t>(m, 5, a1) & 0xFFu) != 0u) return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(m));
        e = h2::rdp(self, 4);
        x = reinterpret_cast<void*>(h2::vcall<uint32_t>(e, 21, static_cast<void*>(buf)));
    }
    return 0u;
}

} // namespace h2::impl
